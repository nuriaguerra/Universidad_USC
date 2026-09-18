/*
 * v4.c - Método de Jacobi: versión SIMD con AVX2 + FMA (optativo)
 * Basada en v1 (secuencial base).
 *
 * Estrategia de vectorización:
 *   - El bucle interno j se vectoriza con intrínsecos AVX2: cada iteración
 *     del bucle vectorial procesa 4 doubles simultáneamente en un registro
 *     YMM de 256 bits.
 *   - Se usa FMA (_mm256_fmadd_pd) para fusionar multiplicación y acumulación
 *     en una sola instrucción (menor latencia, mayor throughput).
 *   - Para evitar la rama if(i!=j), se vectoriza el bucle completo sumando
 *     también a[i][i]*x[i], y luego se descuenta ese término.
 *   - La memoria se reserva alineada a 32 bytes (aligned_alloc) para poder
 *     usar cargas/almacenamientos alineados (_mm256_load_pd / _mm256_store_pd),
 *     más rápidos que sus equivalentes no alineados.
 *   - El tamaño n se redondea al múltiplo de 4 más cercano (padding) para
 *     que el bucle vectorial siempre procese bloques completos de 4 doubles.
 *     Las posiciones extra se inicializan a 0 para no afectar al resultado.
 *
 * Compilación: gcc -O2 -fopenmp -Wall -o v4 v4.c -lm
 * Uso:         ./v4 <n> [c]   (c se ignora en esta versión)
 */

 #include <stdio.h>
 #include <stdlib.h>
 #include <math.h>
 #include <immintrin.h>   /* intrínsecos AVX2 + FMA */
 #include "counter.h"
 
 /* Alineación requerida por _mm256_load_pd / _mm256_store_pd */
 #define ALIGN 32
 
 /* Redondea n al múltiplo de 4 más cercano por arriba */
 static inline int round_up4(int n) {
     return (n + 3) & ~3;
 }
 
 int main(int argc, char *argv[]) {
 
     /* ── Comprobación de argumentos ── */
     if (argc < 2) {
         fprintf(stderr, "Uso: %s <n> [c]\n", argv[0]);
         return EXIT_FAILURE;
     }
     int n = atoi(argv[1]);
     if (n <= 0) {
         fprintf(stderr, "Error: n debe ser un entero positivo.\n");
         return EXIT_FAILURE;
     }
     /* c (número de hilos) se recibe pero se ignora en esta versión */
 
     double tol      = 1e-5;
     int    max_iter = 15000;
 
     /* ── Dimensión paddeada a múltiplo de 4 ──
      * Un registro AVX2 contiene 4 doubles. Si n no es múltiplo de 4,
      * el último bloque quedaría incompleto. Rellenamos con ceros para
      * poder vectorizar sin casos especiales al final del bucle.
      */
     int n_pad = round_up4(n);
 
     /* ── Reserva alineada a 32 bytes ──
      * aligned_alloc(alineación, tamaño): el tamaño debe ser múltiplo
      * de la alineación, de ahí el uso de n_pad en vez de n.
      */
     double *a     = (double *)aligned_alloc(ALIGN, (size_t)n     * n_pad * sizeof(double));
     double *b     = (double *)aligned_alloc(ALIGN, (size_t)n_pad * sizeof(double));
     double *x     = (double *)aligned_alloc(ALIGN, (size_t)n_pad * sizeof(double));
     double *x_new = (double *)aligned_alloc(ALIGN, (size_t)n_pad * sizeof(double));
 
     if (!a || !b || !x || !x_new) {
         fprintf(stderr, "Error: fallo en la reserva de memoria alineada.\n");
         return EXIT_FAILURE;
     }
 
     /* ── Inicialización de las zonas de padding a 0 ──
      * Las columnas extra (n .. n_pad-1) deben ser 0 para que no
      * contribuyan a sigma cuando el bucle vectorial las procese.
      */
     for (int i = 0; i < n; i++) {
         for (int j = n; j < n_pad; j++) {
             a[i * n_pad + j] = 0.0;
         }
     }
     for (int j = n; j < n_pad; j++) {
         b[j] = 0.0;
         x[j] = 0.0;
     }
 
     /* ── Inicialización con valores aleatorios (igual que v1) ── */
     srand(42);
     for (int i = 0; i < n; i++) {
         double row_sum = 0.0;
         for (int j = 0; j < n; j++) {
             double val          = (double)rand() / RAND_MAX;
             a[i * n_pad + j]    = val;
             row_sum            += val;
         }
         a[i * n_pad + i] += row_sum;          /* dominio diagonal */
         b[i]              = (double)rand() / RAND_MAX;
         x[i]              = 0.0;
         x_new[i]          = 0.0;
     }
 
     /* ════════════════════════════════════════════
      * INICIO DE LA MEDICIÓN DE CICLOS
      * ════════════════════════════════════════════ */
     start_counter();
 
     double norm2 = 0.0;
     int    iter  = 0;
 
     for (iter = 0; iter < max_iter; iter++) {
 
         norm2 = 0.0;
 
         for (int i = 0; i < n; i++) {
 
             const double *row = &a[i * n_pad];
 
             /* ── Acumulación vectorial de sigma ──
              *
              * Vectorizamos el bucle j completo (0..n_pad-1) con FMA,
              * incluyendo el elemento diagonal j==i.
              * Luego restamos la contribución diagonal para corregirlo.
              * Esto evita la rama if(i!=j) y mantiene el bucle uniforme.
              *
              * _mm256_fmadd_pd(a, b, c)  →  a*b + c  (FMA: 1 instrucción)
              * _mm256_load_pd            →  carga alineada de 4 doubles
              *
              * vsum acumula los 4 sumas parciales en sus 4 carriles.
              */
             __m256d vsum = _mm256_setzero_pd();
 
             for (int j = 0; j < n_pad; j += 4) {
                 __m256d va = _mm256_load_pd(&row[j]);
                 __m256d vx = _mm256_load_pd(&x[j]);
                 vsum = _mm256_fmadd_pd(va, vx, vsum);
             }
 
             /* ── Reducción horizontal de vsum ──
              * vsum = [s0, s1, s2, s3], hay que sumar los 4 carriles.
              *
              * 1. Separar en mitad baja (s0,s1) y alta (s2,s3)
              * 2. Sumarlas: (s0+s2, s1+s3)
              * 3. hadd:     (s0+s2+s1+s3, ...)
              */
             __m128d lo  = _mm256_castpd256_pd128(vsum);       /* (s0, s1) */
             __m128d hi  = _mm256_extractf128_pd(vsum, 1);     /* (s2, s3) */
             __m128d s2  = _mm_add_pd(lo, hi);                 /* (s0+s2, s1+s3) */
             __m128d s1  = _mm_hadd_pd(s2, s2);                /* (s0+s1+s2+s3, ...) */
             double sigma = _mm_cvtsd_f64(s1);
 
             /* Descontar la contribución diagonal (j == i) que fue sumada */
             sigma -= row[i] * x[i];
 
             /* Nueva estimación (igual que v1) */
             x_new[i] = (b[i] - sigma) / row[i];
 
             /* Contribución a la norma del residuo */
             double diff = x_new[i] - x[i];
             norm2 += diff * diff;
         }
 
         /* ── Actualización de x (vectorizada) ── */
         for (int j = 0; j < n_pad; j += 4) {
             _mm256_store_pd(&x[j], _mm256_load_pd(&x_new[j]));
         }
 
         /* ── Criterio de convergencia ── */
         if (sqrt(norm2) < tol) {
             break;
         }
     }
 
     /* ════════════════════════════════════════════
      * FIN DE LA MEDICIÓN DE CICLOS
      * ════════════════════════════════════════════ */
     double cycles = get_counter();
 
     /* ── Salida ── */
     printf("v4 | n=%d | iter=%d | norm2=%.6e | ciclos=%.0f\n",
            n, iter, norm2, cycles);
     mhz(1, 1);
 
     /* ── Liberación ── */
     free(a);
     free(b);
     free(x);
     free(x_new);
 
     return EXIT_SUCCESS;
 }