/*
 * v2.c - Método de Jacobi: versión secuencial optimizada
 *
 * Compilación: gcc -Wall -o v2 v2.c -lm
 * Uso:         ./v2 <n> [c]      (c se ignora en esta versión)
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "counter.h"

/*
 * Optimización 4: tamaño de bloque para el recorrido en caché.
 * 
 * Para n grande (n=3200), una fila de la matriz ('a') ocupa 3200*8 = 25.6 KB 
 * y el vector 'x' otros 25.6 KB. Ambos no caben en la caché L1 (32 KB), 
 * provocando fallos de caché, acceso a L2/L3 continuamente.
 *
 * Dividiendo el recorrido en bloques de  BLOQUE=64 elementos, cada bloque ocupa 
 * 64*8 = 512 bytes. Un bloque de la fila de 'a' y el bloque de 'x' suman 1 KB, 
 * caben en L1, reduciendo la tasa de fallos.
 */
#define BLOQUE  64

/*
 * Optimización 3: factor de desenrollado del bucle interno.
 * 
 * Al procesar 4 elementos por iteración se reduce el overhead de control
 * del bucle (menos comparaciones) y se permite al procesador solapar 
 * más operaciones, mejorando el aprovechamiento del ancho de banda de caché.
 */
#define BUCLE 4

int main (int argc, char *argv[]) {

    //comprobacion de argumentos
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <n> [c]\n", argv[0]);
        return EXIT_FAILURE;
    }

    int n = atoi(argv[1]);

    if (n <= 0) { //comprobación de que n es un entero positivo
        fprintf(stderr, "Error, n debe ser un entero positivo.\n");
        return EXIT_FAILURE;
    }

    //c es el número de hilos, se recibe pero se ignora en esta versión

    double tolerancia = 1e-5;
    int max_iter = 15000;

    /* Reserva dinámica de memoria
     * La matriz se almacena como array plano (fila mayor): a[i][j] -> a[i*n + j]
    */
    double *a = (double *) malloc((size_t)n * n * sizeof(double));
    double *b = (double *) malloc((size_t)n * sizeof(double));
    double *x = (double *) malloc((size_t)n * sizeof(double));
    double *x_new = (double *) malloc((size_t)n * sizeof(double));

    if (!a || !b || !x || !x_new) { 
        //si no se ha podido reservar memoria para alguno de los arrays
        fprintf(stderr, "Error, fallo en la reserva de memoria.\n");
        return EXIT_FAILURE;
    }

    /* Inicialización con valores aleatorios
     * Para garantizar la convergencia del método de Jacobi la matriz debe
     * ser diagonalmente dominante:  |a[i][i]| > Σ_{j≠i} |a[i][j]|
    */

    srand(42); //semilla fija

    for (int i = 0; i < n; i++) {

        double sum_fila = 0.0;

        for (int j = 0; j < n; j++) {
            double valor = (double)rand() / RAND_MAX;
            a[i*n + j] = valor;
            sum_fila += valor;
        }

        a[i * n + i] += sum_fila; //elemento diagonal incrementado, garantizar dominio diagonal
        b[i] = (double)rand() / RAND_MAX;
        x[i] = 0.0; //estimación inicial del vector solución, inicializada a cero
    }

    //----------------------------------------------
    // Inicio de la medición de ciclos
    //----------------------------------------------

    start_counter();

    double norm2 = 0.0;
    int iter;

    for (iter = 0; iter < max_iter; iter++) {

        norm2 = 0.0;

        //cálculo de la nueva estimación x_new a partir de x
        for (int i = 0; i < n; i++) {

            double sigma = 0.0; // acumulador para la suma 

            /*
             * Optimización 1: reducimos instrucciones
             *
             * En v1 el bucle recorre j de 0 a n, comprobando que i!=j en cada iteración,
             * esta condición se evalúa n veces por fila. Para mejorar esto,
             * dividimos el bucle en dos rangos que excluyen la diagonal, eliminando el if:
             * 
             *   - Rango izquierdo:  j en [0, i) --- elementos antes de a[i][i]
             *   - Rango derecho:    j en (i, n) --- elementos después de a[i][i]
             * 
             * Esto reduce el número de instrucciones ejecutadas (no hay if) y mejora la predicción
             *\
             
            /* Optimización 4:
             * 
             * En lugar de recorrer elemento a elemento, se hace en bloques de BLOQUE
             * elementos. Así, en cada bloque, los elemetos de 'a' y 'x' caben en L1.
            \*
            
            /* Optimización 3:
             * 
             * Se procesan 4 elementos por iteración del bucle, reduciendo el
             * overhead de control (menos incrementos y comparaciones).
            */

            // Rango izquierdo, j en [0, i)
            for (int ji = 0; ji < i; ji += BLOQUE) {
                //No se puede superar i, que es el límite del rango

                int jfin = (ji + BLOQUE < i) ? ji + BLOQUE : i; // si el bloque se pasa de i, ajustamos el límite a i
                int j = ji;

                //procesa 4 elementos por iteración
                while (j <= jfin - BUCLE) {
                    sigma += a[i * n + j] * x[j];
                    sigma += a[i * n + j + 1] * x[j + 1];
                    sigma += a[i * n + j + 2] * x[j + 2];
                    sigma += a[i * n + j + 3] * x[j + 3];

                    j += BUCLE;
                }

                //Elementos restantes que no completan un grupo de BUCLE (cuando no es múltiplo de 4)
                while (j < jfin) {
                    sigma += a[i * n + j] * x[j];
                    j++;
                }
            }

            // Rango derecho, j en (i, n)
            for (int jd = i + 1; jd < n; jd += BLOQUE) {
                //No se puede superar n, que es el límite del rango
                int jfin = (jd + BLOQUE < n) ? jd + BLOQUE : n;
                int j = jd;

                //procesa 4 elementos por iteración
                while (j <= jfin - BUCLE) {
                    sigma += a[i * n + j] * x[j];
                    sigma += a[i * n + j + 1] * x[j + 1];
                    sigma += a[i * n + j + 2] * x[j + 2];
                    sigma += a[i * n + j + 3] * x[j + 3];

                    j += BUCLE;
                }
                /* Bucle de limpieza */
                while (j < jfin) {
                    sigma += a[i * n + j] * x[j];
                    j++;
                }
            }

            // Cálculo de x_new[i] usando la fórmula de Jacobi: x_new[i] = (b[i] - sigma) / a[i][i]
            x_new[i] = (b[i] - sigma) / a[i * n + i];

        }

        /*
         * Optimización 2: fusión de lazos 
         * En v1 se realizava el cálculo de norm2 dentro del bucle de i y la copia x_new 
         * de x en bucle separado posterior. Por lo que 'x' y 'x_new' se recorrían dos veces.
         *
         * Fusionamos ambas operaciones en un único bucle:
         * calculamos diff, acumulamos norm2 y copiamos x_new en el mismo
         * recorrido. Al terminar el bucle, 'x' y 'x_new' han sido accedidos recientemente,
         * por lo que este bucle de fusión los encontrará en L1/L2 sin generar fallos.
         */

        for (int i = 0; i < n; i++) {

            double diff = x_new[i] - x[i]; //cálculo de la diferencia entre la nueva y la antigua estimación para x[i]
            norm2 += diff * diff; //acumulación de la norma al cuadrado de la diferencia
            x[i] = x_new[i]; //actualización de x con la nueva estimación para la siguiente iteración
        }

        // Comprobación de convergencia: si la raíz cuadrada de norm2 es menor que la tolerancia, se considera que se ha convergido y se sale del bucle
        if (sqrt(norm2) < tolerancia) {
            break;
        }

    }

    //----------------------------------------------
    // Fin de la medición de ciclos
    //----------------------------------------------

    double ciclos = get_counter();

    //Resultados
    printf("v2 ; n=%d ; iter=%d ; norm2=%.6e ; ciclos=%.0f\n", n, iter, norm2, ciclos);

    // Medición de la frecuencia del procesador
    mhz(1, 1);

    // Liberación de memoria dinámica
    free(a);
    free(b);
    free(x);
    free(x_new);

    return EXIT_SUCCESS;
}