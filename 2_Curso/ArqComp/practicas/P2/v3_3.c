/*
 * v3_3.c - Jacobi paralelo: comparación CRITICAL vs REDUCTION.
 *
 * El problema: norm2 es una variable compartida que todos los hilos
 * necesitan actualizar. Hay dos formas de hacerlo correctamente:
 *
 * OPCIÓN A - critical:
 *   Cada hilo, cuando va a sumar su diff*diff a norm2, entra en una
 *   sección crítica: los demás hilos esperan fuera hasta que termine.
 *   Esto serializa completamente la acumulación de norm2 → cuello de botella.
 *
 * OPCIÓN B - reduction(+:norm2):
 *   Cada hilo tiene su propia copia PRIVADA de norm2 inicializada a 0.
 *   Cada hilo acumula en su copia local sin ninguna sincronización.
 *   Al terminar el bucle, OpenMP suma todas las copias privadas y las
 *   combina con la variable original. Una sola sincronización al final
 *   en lugar de una por cada iteración de i → mucho más eficiente.
 *
 * Este fichero implementa REDUCTION (la opción correcta).
 * Para comparar, cambia 'reduction(+:norm2)' por 'critical' como en v3_1.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>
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

    int num_hilos = 1;
    if (argc >= 3) {
        num_hilos = atoi(argv[2]);
        if (num_hilos <= 0) num_hilos = 1;
    }
    omp_set_num_threads(num_hilos);

    double tolerancia = 1e-5;
    int max_iter = 15000;

    double *a     = (double *)malloc((size_t)n * n * sizeof(double));
    double *b     = (double *)malloc((size_t)n     * sizeof(double));
    double *x     = (double *)malloc((size_t)n     * sizeof(double));
    double *x_new = (double *)malloc((size_t)n     * sizeof(double));

    if (!a || !b || !x || !x_new) {
        fprintf(stderr, "Error, fallo en la reserva de memoria.\n");
        return EXIT_FAILURE;
    }

    srand(42);
    for (int i = 0; i < n; i++) {
        double sum_fila = 0.0;
        for (int j = 0; j < n; j++) {
            double valor = (double)rand() / RAND_MAX;
            a[i*n + j]   = valor;
            sum_fila    += valor;
        }
        a[i*n + i] += sum_fila;
        b[i]        = (double)rand() / RAND_MAX;
        x[i]        = 0.0;
    }

    start_counter();

    double norm2 = 0.0;
    int    iter;

    for (iter = 0; iter < max_iter; iter++) {

        norm2 = 0.0;

        /* REDUCTION vs CRITICAL:
         *
         * Con reduction(+:norm2): cada hilo acumula en su copia local
         * de norm2 sin esperar a los demás. Al salir del bucle OpenMP
         * suma todas las copias locales automáticamente.
         * → Una sola sincronización por iteración del while exterior.
         *
         * Si usaras critical aquí en su lugar:
         *   #pragma omp parallel for schedule(static)
         *   for (int i ...) {
         *       ...
         *       #pragma omp critical
         *       { norm2 += diff * diff; }   ← un bloqueo por cada i
         *   }
         * → n sincronizaciones por iteración → mucho más lento.         */
        #pragma omp parallel for schedule(static) reduction(+:norm2)
        for (int i = 0; i < n; i++) {
            double sigma = 0.0;

            for (int j = 0; j < n; j++) {
                if (i != j) {
                    sigma += a[i * n + j] * x[j];
                }
            }

            x_new[i] = (b[i] - sigma) / a[i * n + i];

            double diff = x_new[i] - x[i];
            norm2 += diff * diff; /* cada hilo suma en su copia privada */
        }

        for (int i = 0; i < n; i++) {
            x[i] = x_new[i];
        }

        if (sqrt(norm2) < tolerancia) {
            break;
        }
    }

    double ciclos = get_counter();

    printf("v3_3 , n=%d , hilos=%d , iter=%d , norm2=%.6e , ciclos=%.0f\n", n, num_hilos, iter, norm2, ciclos);
    mhz(1, 1);

    free(a); free(b); free(x); free(x_new);
    return EXIT_SUCCESS;
}