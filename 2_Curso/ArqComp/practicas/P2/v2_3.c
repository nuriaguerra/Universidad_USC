#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "counter.h"

#define BUCLE 4
 
int main(int argc, char *argv[]) {
 
    //Comprobación de argumentos
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <n> [c]\n", argv[0]);
        return EXIT_FAILURE;
    }

    int n = atoi(argv[1]);
    if (n <= 0) {
        fprintf(stderr, "Error, n debe ser un entero positivo.\n");
        return EXIT_FAILURE;
    }
    
    // c es el número de hilos, se recibe pero se ignora en esta versión

    double tolerancia = 1e-5;
    int max_iter = 15000;
 
    /* Reserva dinámica de memoria
     * La matriz se almacena como array plano (fila mayor): a[i][j]  →  a[i*n + j]
     */

    double *a = (double *)malloc((size_t)n * n * sizeof(double)); // matriz de coeficientes
    double *b = (double *)malloc((size_t)n * sizeof(double)); // vector de términos independientes
    double *x = (double *)malloc((size_t)n * sizeof(double)); // vector para la estimación actual de la solución
    double *x_new = (double *)malloc((size_t)n * sizeof(double)); // vector para la nueva estimación en cada iteración

    if (!a || !b || !x || !x_new) {
        fprintf(stderr, "Error, fallo en la reserva de memoria.\n");
        return EXIT_FAILURE;
    }
 
    /* Inicialización con valores aleatorios
     * 
     * Para garantizar la convergencia del método de Jacobi la matriz debe
     * ser diagonalmente dominante:  |a[i][i]| > Σ_{j≠i} |a[i][j]|
     * Se consigue sumando la suma total de la fila al elemento diagonal.
     */

    srand(42); // semilla fija

    for (int i = 0; i < n; i++) {
        double sum_fila = 0.0; // para acumular la suma de los elementos de la fila i

        for (int j = 0; j < n; j++) {

            double valor = (double)rand() / RAND_MAX; // valor aleatorio entre 0 y 1
            a[i*n +j] = valor; //asignación a la matriz
            sum_fila += valor;
        }

        a[i*n + i] += sum_fila; // elemento diagonal incrementado, garantizar dominio diagonal
        b[i] = (double)rand() / RAND_MAX; // vector de términos independientes con valores aleatorios entre 0 y 1
        x[i] = 0.0; // estimación inicial del vector solución, inicializada a cero
    }
 
    //----------------------------------------------
    // Inicio de la medición de ciclos
    //----------------------------------------------
     
    start_counter(); // función que inicia el contador de ciclos
 
    double norm2 = 0.0; //la norma del vector al cuadrado
    int iter; //contador de iteraciones
 
    for (iter = 0; iter < max_iter; iter++) {
 
        norm2 = 0.0; //reiniciar la norma en cada iteración
 
        //Cálculo de la nueva estimación
        for (int i = 0; i < n; i++) {
            double sigma = 0.0; //acumulador de suma de términos fuera de la diagonal
 
            int j = 0;
            for (; j <= n - BUCLE; j += BUCLE) {
                if (j     != i) sigma += a[i * n + j    ] * x[j    ];
                if (j + 1 != i) sigma += a[i * n + j + 1] * x[j + 1];
                if (j + 2 != i) sigma += a[i * n + j + 2] * x[j + 2];
                if (j + 3 != i) sigma += a[i * n + j + 3] * x[j + 3];
            }
            // Limpieza: elementos sobrantes
            for (; j < n; j++) {
                if (j != i) sigma += a[i * n + j] * x[j];
            }
 
            x_new[i] = (b[i] - sigma) / a[i * n + i]; // cálculo de la nueva estimación para x[i]
 
            // Cálculo de la norma al cuadrado de la diferencia entre la nueva y la antigua estimación
            double diff = x_new[i] - x[i];
            norm2 += diff * diff;
        }
 
        //Acumulación de la nueva solución
        for (int i = 0; i < n; i++) {
            x[i] = x_new[i];
        }
 
        // Comprobación de convergencia: si la raíz cuadrada de norm2 es menor que la tolerancia, se considera que se ha convergido y se sale del bucle
        if (sqrt(norm2) < tolerancia) {
            break;
        }
    }
 
    //----------------------------------------------
    // Fin de la medición de ciclos
    //----------------------------------------------

    double ciclos = get_counter(); //obtiene número de ciclos transcurridos
 
    /* ── Salida de resultados ── */
    printf("v2_3 , n=%d , iter=%d , norm2=%.6e , ciclos=%.0f\n", n, iter, norm2, ciclos);

    //Estimación de la frecuencia del procesador en MHz 
    mhz(1, 1);
 
    // Liberación de memoria dinámica
    free(a);
    free(b);
    free(x);
    free(x_new);
 
    return EXIT_SUCCESS;
}