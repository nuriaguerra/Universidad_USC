/*
 * v3_2.c - Jacobi paralelo: estudio de SCHEDULING.
 *
 * Se prueba schedule(static), schedule(dynamic) y schedule(guided).
 * Para cambiar el schedule basta recompilar cambiando la directiva.
 *
 * - static:  reparte bloques fijos de filas. Óptimo cuando todas las
 *            filas tienen el mismo coste.
 * - dynamic: cada hilo coge una fila nueva cuando termina la anterior.
 *            Útil si el coste por iteración varía mucho.
 * - guided:  como dynamic pero los bloques empiezan grandes y se van
 *            reduciendo. Compromiso entre static y dynamic.
 *
 * En este problema el coste es uniforme, por lo que se espera que
 * static sea el más rápido.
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
        if (num_hilos <= 0){
            num_hilos = 1;
        }
    }
    omp_set_num_threads(num_hilos);

    double tolerancia = 1e-5;
    int max_iter = 15000;

    double *a = (double *)malloc((size_t)n * n * sizeof(double));
    double *b = (double *)malloc((size_t)n * sizeof(double));
    double *x = (double *)malloc((size_t)n * sizeof(double));
    double *x_new = (double *)malloc((size_t)n * sizeof(double));

    if (!a || !b || !x || !x_new) {
        fprintf(stderr, "Error, fallo en la reserva de memoria.\n");
        return EXIT_FAILURE;
    }

    srand(42);
    for (int i = 0; i < n; i++) {
        double sum_fila = 0.0;

        for (int j = 0; j < n; j++) {
            double valor = (double)rand() / RAND_MAX;
            a[i*n + j] = valor;
            sum_fila += valor;
        }

        a[i*n + i] += sum_fila;
        b[i] = (double)rand() / RAND_MAX;
        x[i] = 0.0;
    }

    start_counter();

    double norm2 = 0.0;
    int iter;

    for (iter = 0; iter < max_iter; iter++) {

        norm2 = 0.0;

        /* SCHEDULING:
         * Cambia schedule(static) por schedule(dynamic) o schedule(guided)
         * para comparar rendimientos.
         *
         * static:   divide las n filas en bloques iguales asignados a cada
         *           hilo desde el principio. Sin overhead de reparto.
         * dynamic:  cada hilo pide una fila nueva al terminar. Mayor
         *           flexibilidad pero más overhead de coordinación.
         * guided:   bloques decrecientes. Reduce el overhead frente a
         *           dynamic manteniendo algo de flexibilidad.         */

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
            norm2 += diff * diff;
        }

        for (int i = 0; i < n; i++) {
            x[i] = x_new[i];
        }

        if (sqrt(norm2) < tolerancia) {
            break;
        }
    }

    double ciclos = get_counter();

    printf("v3_2 , n=%d , hilos=%d , iter=%d , norm2=%.6e , ciclos=%.0f\n", n, num_hilos, iter, norm2, ciclos);
    mhz(1, 1);

    free(a); free(b); free(x); free(x_new);
    return EXIT_SUCCESS;
}