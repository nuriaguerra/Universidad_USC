/*
 * v4.c - Método de Jacobi: versión SIMD con extensiones AVX2 + FMA
 * Implementación alternativa al apartado ii), usando paralelismo a nivel
 * de datos: cada instrucción AVX opera sobre 4 doubles simultáneamente.
 *
 * Restricciones del enunciado:
 *   - No se permiten funciones "u" (memoria no alineada): usamos _mm256_load_pd
 *     en lugar de _mm256_loadu_pd.
 *   - Memoria alineada a 32 bytes con aligned_alloc (estándar C11).
 *   - Cabecera obligatoria: #include <immintrin.h>
 *
 * Compilación (makefile): gcc -mavx2 -mfma -Wall -o v4 v4.c -lm
 * Uso: ./v4 <n> [c]     (c se ignora en esta versión)
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <immintrin.h>
#include "counter.h"
 
int main(int argc, char *argv[]) {
 
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <n> [c]\n", argv[0]);
        return EXIT_FAILURE;
    }
    int n = atoi(argv[1]);
    if (n <= 0) {
        fprintf(stderr, "Error, n debe ser un entero positivo.\n");
        return EXIT_FAILURE;
    }
    /* c se recibe pero se ignora en esta versión */

    double tolerancia = 1e-5;
    int    max_iter   = 15000;

    /* ── Reserva de memoria ALINEADA a 32 bytes ──────────────────────────
      * AVX2 opera con registros de 256 bits = 32 bytes = 4 doubles.
      * _mm256_load_pd (versión alineada, obligatoria por el enunciado)
      * requiere que la dirección de memoria sea múltiplo de 32 bytes.
      * aligned_alloc(alineación, tamaño) garantiza esa alineación.
      *
      * El tamaño debe ser múltiplo de la alineación: redondeamos n al
      * siguiente múltiplo de 4 (4 doubles = 32 bytes) para que:
      *   1. Cada fila de la matriz esté alineada a 32 bytes.
      *   2. El bucle vectorial no se salga del array.
      * Los elementos extra se inicializan a 0 y no afectan al resultado.
      *
      * IMPORTANTE: el stride de fila es n_alineado, no n. Por eso todos
      * los accesos a la matriz usan a[i * n_alineado + j]. */
    int n_alineado = (n + 3) & ~3; /* redondeo al siguiente múltiplo de 4 */
 
    double *a     = (double *)aligned_alloc(32, (size_t)n * n_alineado * sizeof(double));
    double *b     = (double *)aligned_alloc(32, (size_t)n_alineado     * sizeof(double));
    double *x     = (double *)aligned_alloc(32, (size_t)n_alineado     * sizeof(double));
    double *x_new = (double *)aligned_alloc(32, (size_t)n_alineado     * sizeof(double));
 
    if (!a || !b || !x || !x_new) {
        fprintf(stderr, "Error, fallo en la reserva de memoria.\n");
        return EXIT_FAILURE;
    }
 
    /* Inicializamos TODO el array a 0, incluidos los elementos de relleno.
      * Así los elementos extra (posiciones n..n_alineado-1) valen 0 y
      * no contaminan la suma sigma cuando el bucle vectorial los procese. */
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n_alineado; j++) {
            a[i * n_alineado + j] = 0.0;
        }
    }
    for (int j = 0; j < n_alineado; j++) {
        b[j] = 0.0;
        x[j] = 0.0;
        x_new[j] = 0.0;
    }
 
    /* Inicialización con valores aleatorios, matriz diagonalmente dominante */
    srand(42);
    for (int i = 0; i < n; i++) {
        double sum_fila = 0.0;
        for (int j = 0; j < n; j++) {
            double valor = (double)rand() / RAND_MAX;
            a[i * n_alineado + j] = valor;  /* stride = n_alineado */
            sum_fila += valor;
        }
        a[i * n_alineado + i] += sum_fila;  /* dominio diagonal */
        b[i] = (double)rand() / RAND_MAX;
        x[i] = 0.0;
    }
 
    //----------------------------------------------
    // Inicio de la medición de ciclos
    //----------------------------------------------
    start_counter();
 
    double norm2 = 0.0;
    int    iter;
 
    for (iter = 0; iter < max_iter; iter++) {

        norm2 = 0.0;
 
        for (int i = 0; i < n; i++) {
 
            /* ── Cálculo vectorial de sigma ──────────────────────────────
              * sigma = Σ_{j≠i} a[i][j] * x[j]
              *
              * Estrategia:
              *   1. Acumulamos la suma COMPLETA de la fila (incluyendo j=i)
              *      con instrucciones AVX2+FMA que procesan 4 doubles a la vez.
              *   2. Restamos el término diagonal: sigma -= a[i][i] * x[i].
              * Esto equivale al if(i!=j) de v1 pero sin rama condicional
              * en el bucle interno, aprovechando el ancho de banda vectorial.
              *
              * _mm256_load_pd: carga 4 doubles ALINEADOS en un registro YMM.
              *   No usamos _mm256_loadu_pd (no alineada) porque el enunciado
              *   prohíbe las funciones "u".
              *
              * _mm256_fmadd_pd(a, b, c): calcula a*b+c en una sola instrucción
              *   FMA (Fused Multiply-Add). Más rápido y preciso que mul+add.
             *   Procesa 4 doubles simultáneamente.                          */
 
            /* Acumulador vectorial: 4 sumas parciales en paralelo */
            __m256d vsigma = _mm256_setzero_pd();  /* {0, 0, 0, 0} */
 
            /* Bucle vectorial: procesa 4 elementos por iteración.
             * El bucle llega hasta n_alineado (múltiplo de 4), por lo que
             * no hay elementos sobrantes ni necesidad de bucle de limpieza.
             * Los elementos de padding valen 0, así que no afectan a sigma. */
            for (int j = 0; j <= n_alineado - 4; j += 4) {
                /* Carga 4 doubles de la fila i de la matriz a */
                __m256d va = _mm256_load_pd(&a[i * n_alineado + j]);
 
                /* Carga 4 doubles del vector x */
                __m256d vx = _mm256_load_pd(&x[j]);
 
                /* FMA: vsigma += va * vx  (4 productos-sumas simultáneos) */
                vsigma = _mm256_fmadd_pd(va, vx, vsigma);
            }
 
            /* ── Reducción horizontal de vsigma ──────────────────────────
              * vsigma = {s0, s1, s2, s3}, necesitamos sigma = s0+s1+s2+s3.
              *
              *   low128  = castpd256_pd128(vsigma)      → {s0, s1}
              *   high128 = extractf128_pd(vsigma, 1)    → {s2, s3}
              *   sum128  = add_pd(low128, high128)       → {s0+s2, s1+s3}
              *   hadd    = hadd_pd(sum128, sum128)       → {s0+s1+s2+s3, s0+s1+s2+s3}
              *   sigma   = cvtsd_f64(hadd)               → extrae el double bajo  */
            __m128d low128  = _mm256_castpd256_pd128(vsigma);
            __m128d high128 = _mm256_extractf128_pd(vsigma, 1);
            __m128d sum128  = _mm_add_pd(low128, high128);
            __m128d hadd    = _mm_hadd_pd(sum128, sum128);
            double  sigma   = _mm_cvtsd_f64(hadd);
 
            /* Restamos el término diagonal incluido en la suma vectorial */
            sigma -= a[i * n_alineado + i] * x[i];
 
            x_new[i] = (b[i] - sigma) / a[i * n_alineado + i];
 
            double diff = x_new[i] - x[i];
            norm2 += diff * diff;
 
        } /* fin bucle i */
 
        /* ── Actualización vectorial de x ────────────────────────────────
         * x y x_new están alineados y tienen tamaño n_alineado (múltiplo
         * de 4), por lo que podemos vectorizar la copia directamente. */
        for (int i = 0; i < n_alineado; i += 4) {
            _mm256_store_pd(&x[i], _mm256_load_pd(&x_new[i]));
        }
 
        if (sqrt(norm2) < tolerancia) {
            break;
        }
 
    } /* fin bucle iter */
 
    //----------------------------------------------
    // Fin de la medición de ciclos
    //----------------------------------------------
    double ciclos = get_counter();
 
    printf("v4 ; n=%d ; iter=%d ; norm2=%.6e ; ciclos=%.0f\n",
           n, iter, norm2, ciclos);
    mhz(1, 1);
 
    free(a);
    free(b);
    free(x);
    free(x_new);
 
    return EXIT_SUCCESS;
}