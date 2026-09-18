/*
 * v3.c - Método de Jacobi: versión PARALELA con OpenMP
 * Basada en v1 (secuencial base), añadiendo únicamente directivas OpenMP.
 *
 * Optimizaciones estudiadas:
 *   1. Variación del número de hilos (argumento c en línea de comandos).
 *   2. Schedule estático (mejor para carga uniforme de este problema).
 *   3. Cláusula 'reduction' para norm2 (evita la serialización de 'critical').
 *   4. Hilos mantenidos entre iteraciones: '#pragma omp parallel' envuelve
 *      el bucle completo; '#pragma omp for' interno sincroniza sin destruir
 *      hilos en cada iteración.
 *
 * Solo se usan directivas OpenMP 3.0.
 *
 * Compilación: gcc -O2 -mavx2 -mfma -Wall -o v3 v3.c -lm
 * Uso:         ./v3 <n> [c]   (c = número de hilos, por defecto 1)
 */

 #include <stdio.h>
 #include <stdlib.h>
 #include <math.h>
 #include <omp.h>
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
 
     /* Número de hilos: opcional, por defecto 1 */
     int num_threads = 1;
     if (argc >= 3) {
         num_threads = atoi(argv[2]);
         if (num_threads <= 0) num_threads = 1;
     }
     omp_set_num_threads(num_threads);
 
     double tol      = 1e-5;
     int    max_iter = 15000;
 
     /* ── Reserva dinámica de memoria ── */
     double *a     = (double *)malloc((size_t)n * n * sizeof(double));
     double *b     = (double *)malloc((size_t)n     * sizeof(double));
     double *x     = (double *)malloc((size_t)n     * sizeof(double));
     double *x_new = (double *)malloc((size_t)n     * sizeof(double));
 
     if (!a || !b || !x || !x_new) {
         fprintf(stderr, "Error: fallo en la reserva de memoria.\n");
         return EXIT_FAILURE;
     }
 
     /* ── Inicialización (idéntica a v1) ── */
     srand(42);
     for (int i = 0; i < n; i++) {
         double row_sum = 0.0;
         for (int j = 0; j < n; j++) {
             double val   = (double)rand() / RAND_MAX;
             a[i * n + j] = val;
             row_sum     += val;
         }
         a[i * n + i] += row_sum;
         b[i]          = (double)rand() / RAND_MAX;
         x[i]          = 0.0;
     }
 
     double norm2      = 0.0;
     double last_norm2 = 0.0;
     int    iter       = 0;
     int    converged  = 0;
 
     /* ════════════════════════════════════════════
      * INICIO DE LA MEDICIÓN DE CICLOS
      * ════════════════════════════════════════════ */
     start_counter();
 
     /* ── Los hilos se crean UNA sola vez aquí y se mantienen vivos
      *    durante todas las iteraciones del algoritmo (optimización 4).
      *    Sin este pragma, cada llamada a un 'parallel for' crearía y
      *    destruiría los hilos, con un overhead significativo. ── */
 #pragma omp parallel shared(a, b, x, x_new, norm2, last_norm2, iter, converged, n)
     {
         while (!converged && iter < max_iter) {
 
             /* ── Cálculo de x_new en paralelo ──
              *
              * 'schedule(static)': reparte bloques contiguos de filas entre
              * hilos. Óptimo para carga uniforme (todas las filas cuestan igual).
              *
              * 'reduction(+:norm2)': al entrar al 'for', cada hilo recibe una
              * copia PRIVADA de norm2 inicializada a 0 (valor neutro del +).
              * Cada hilo acumula en su copia local sin sincronización.
              * Al salir del 'for', OpenMP suma todos los parciales y los
              * combina con el valor original de norm2 (shared).
              * Equivalente a 'critical' pero sin serialización entre hilos.
              * El reset a 0.0 que hace 'single' al final de la iteración
              * es necesario para que la siguiente iteración parta de 0. ── */
 #pragma omp for schedule(static) reduction(+:norm2)
             for (int i = 0; i < n; i++) {
                 double sigma = 0.0;
 
                 /* Igual que v1: bucle j con rama if (i != j) */
                 for (int j = 0; j < n; j++) {
                     if (i != j) {
                         sigma += a[i * n + j] * x[j];
                     }
                 }
 
                 x_new[i] = (b[i] - sigma) / a[i * n + i];
 
                 double diff = x_new[i] - x[i];
                 norm2 += diff * diff;
             }
             /* Barrera implícita: todos los hilos terminaron x_new
              * y norm2 tiene la suma completa. */
 
             /* ── Actualización de x en paralelo ── */
 #pragma omp for schedule(static)
             for (int i = 0; i < n; i++) {
                 x[i] = x_new[i];
             }
             /* Barrera implícita */
 
             /* ── Criterio de convergencia (ejecutado por un solo hilo) ──
              * 'single' tiene barrera implícita al final: todos los hilos
              * esperan aquí y ven los valores actualizados de converged y
              * norm2 antes de volver al while. ── */
 #pragma omp single
             {
                 last_norm2 = norm2;
                 iter++;
                 if (sqrt(norm2) < tol) {
                     converged = 1;
                 }
                 norm2 = 0.0;   /* reset para la siguiente iteración */
             }
         }
     } /* fin región paralela: hilos destruidos aquí */
 
     /* ════════════════════════════════════════════
      * FIN DE LA MEDICIÓN DE CICLOS
      * ════════════════════════════════════════════ */
     double cycles = get_counter();
 
     /* ── Salida ── */
     printf("v3 | n=%d | iter=%d | norm2=%.6e | ciclos=%.0f\n",
            n, iter, last_norm2, cycles);
     mhz(1, 1);
 
     /* ── Liberación ── */
     free(a);
     free(b);
     free(x);
     free(x_new);
 
     return EXIT_SUCCESS;
 }