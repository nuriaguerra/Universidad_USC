/*
 * v3_1.c - Jacobi paralelo: SOLO variación del número de hilos.
 *
 * Se añade únicamente '#pragma omp parallel for' sobre el bucle principal.
 * El número de hilos se controla con el argumento c (por defecto 1).
 * Todo lo demás es idéntico a v1.
 *
 * Esto nos permite medir el efecto puro de añadir más hilos sin ninguna
 * otra optimización OpenMP.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>
#include "counter.h"

int main(int argc, char *argv[]) {

    //comprobación de argumentos
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <n> [c]\n", argv[0]);
        return EXIT_FAILURE;
    }
    int n = atoi(argv[1]);

    if (n <= 0) {
        fprintf(stderr, "Error, n debe ser un entero positivo.\n");
        return EXIT_FAILURE;
    }

    //Leemos c: número de hilos. Si no se da, por defecto 1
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

    //Inicialización de a, b, x (idéntica a v1)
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

    //----------------------------------------------
    // Inicio de la medición de ciclos
    // La sobrecarga de crear/destruir hilos en cada iteración se incluye en la medición
    //----------------------------------------------
    start_counter();

    double norm2 = 0.0;
    int iter;

    for (iter = 0; iter < max_iter; iter++) {

        norm2 = 0.0;

        /* Paralelo 1 - Variación de hilos:
         * 'parallel for' reparte las filas entre num_hilos hilos.
         * Cada hilo calcula su trozo de 'x_new' de forma independiente
         * porque cada fila i solo lee x[] (no lo modifica) y escribe
         * en x_new[i] (posición exclusiva de cada hilo -> sin carreras).
         *
         * norm2 se acumula con 'critical'.
         * El schedule por defecto es static*/
        #pragma omp parallel for
        for (int i = 0; i < n; i++) {
            double sigma = 0.0;

            for (int j = 0; j < n; j++) {
                if (i != j) {
                    sigma += a[i * n + j] * x[j];
                }
            }

            x_new[i] = (b[i] - sigma) / a[i * n + i];

            double diff = x_new[i] - x[i];

            /* critical: solo un hilo a la vez puede acumular en norm2.
             * Esto es correcto pero serializa esta parte */
            #pragma omp critical
            {
                norm2 += diff * diff;
            }
        }

        for (int i = 0; i < n; i++) {
            x[i] = x_new[i];
        }

        if (sqrt(norm2) < tolerancia) {
            break;
        }
    }

    double ciclos = get_counter();

    printf("v3_1 , n=%d , hilos=%d , iter=%d , norm2=%.6e , ciclos=%.0f\n", n, num_hilos, iter, norm2, ciclos);
    mhz(1, 1);

    free(a); free(b); free(x); free(x_new);
    return EXIT_SUCCESS;
}