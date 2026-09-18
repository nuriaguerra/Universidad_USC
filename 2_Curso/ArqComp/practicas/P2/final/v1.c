/*
 * v1.c - Método de Jacobi: versión secuencial BASE
 * Traducción directa del pseudocódigo, sin ninguna optimización.
 *
 * Compilación: gcc -O0 -Wall -o v1 v1.c -lm
 * Uso:         ./v1 <n> [c]      (c se ignora en esta versión)
 */

 #include <stdio.h>
 #include <stdlib.h>
 #include <math.h>
 #include "counter.h"
 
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
 
     /* ── Reserva dinámica de memoria ──
      * La matriz se almacena como array plano (fila mayor):
      *   a[i][j]  →  a[i*n + j]
      */    
     double *a     = (double *)malloc((size_t)n * n * sizeof(double));
     double *b     = (double *)malloc((size_t)n     * sizeof(double));
     double *x     = (double *)malloc((size_t)n     * sizeof(double));
     double *x_new = (double *)malloc((size_t)n     * sizeof(double));
 
     if (!a || !b || !x || !x_new) {
         fprintf(stderr, "Error: fallo en la reserva de memoria.\n");
         return EXIT_FAILURE;
     }
 
     /* ── Inicialización con valores aleatorios ──
      * Para garantizar la convergencia del método de Jacobi la matriz debe
      * ser diagonalmente dominante:  |a[i][i]| > Σ_{j≠i} |a[i][j]|
      * Se consigue sumando la suma total de la fila al elemento diagonal.
      */
     srand(42);
     for (int i = 0; i < n; i++) {
         double row_sum = 0.0;
         for (int j = 0; j < n; j++) {
             double val    = (double)rand() / RAND_MAX;
             a[i * n + j]  = val;
             row_sum      += val;
         }
         a[i * n + i] += row_sum;                    /* dominio diagonal */
         b[i]          = (double)rand() / RAND_MAX;
         x[i]          = 0.0;                        /* estimación inicial */
     }
 
     //INICIO DE LA MEDICIÓN DE CICLOS
     
     start_counter();
 
     double norm2 = 0.0;
     int    iter;
 
     for (iter = 0; iter < max_iter; iter++) {
 
         norm2 = 0.0;
 
         /* ── Cálculo de la nueva estimación ── */
         for (int i = 0; i < n; i++) {
             double sigma = 0.0;
 
             /* Suma de los términos fuera de la diagonal */
             for (int j = 0; j < n; j++) {
                 if (i != j) {
                     sigma += a[i * n + j] * x[j];
                 }
             }
 
             x_new[i] = (b[i] - sigma) / a[i * n + i];
 
             /* Contribución a la norma del residuo */
             double diff = x_new[i] - x[i];
             norm2 += diff * diff;
         }
 
         /* ── Actualización del vector solución ── */
         for (int i = 0; i < n; i++) {
             x[i] = x_new[i];
         }
 
         /* ── Criterio de parada ── */
         if (sqrt(norm2) < tol) {
             break;
         }
     }
 
     //FIN DE LA MEDICIÓN DE CICLOS

     double cycles = get_counter();
 
     /* ── Salida de resultados ── */
     printf("v1 | n=%d | iter=%d | norm2=%.6e | ciclos=%.0f\n",
            n, iter, norm2, cycles);
 
     /* Estimación de la frecuencia del reloj */
     mhz(1, 1);
 
     /* ── Liberación de memoria ── */
     free(a);
     free(b);
     free(x);
     free(x_new);
 
     return EXIT_SUCCESS;
 }