#include <stdio.h>
#include <stdlib.h>
#include <time.h> //para medir o tempo de execución
#include "experimentos.h" //Onde están cada unha das funcións para os experimentos e onde está definida a variable global n

int main (int argc, char **argv) {

    if (argc != 4) {// Comprobamos que se pasaron os argumentos correctos
        printf("Uso: %s tam_inicial tam_final paso\n", argv[0]); // O paso é a cantidade pola que queremos incrementar n (ex. de 10 en 10)
        return 1;
    }

    int tam_inicial = atoi(argv[1]); // Convertimos cando un dos argumentos a enteiros
    int tam_final = atoi(argv[2]);
    int paso = atoi(argv[3]);

    int tipoExperimento;

    FILE *fPares = fopen("temposPares.txt", "w"); // Abrimos o ficheiro para gardar os tempos de cada proceso
    FILE *fQuick = fopen("temposQuicksort.txt", "w");
    FILE *fInser = fopen("temposInsercion.txt", "w");

    if (!fPares || !fQuick || !fInser) { // Comprobamos que se abriron correctamente os ficheiros
        printf("Erro ao abrir os ficheiros\n");
        return 1;
    }

    do {
        // Pedimos ao usuario que escolla o tipo de experimento
        printf("\nSeleccione o tipo de experimento:\n");
        printf("1 - Buscar pares que sumen unha cantidade dada\n");
        printf("2 - Ordenación por Quicksort\n");
        printf("3 - Ordenación por Inserción\n");
        printf("4 - Saír\n");
        printf("Introduce o número do experimento: ");
        scanf("%d", &tipoExperimento);

        if (tipoExperimento == 4) {
            break; // Se o usuario elixe 0, saímos do bucle e finalizamos o programa
        }

        srand(time(NULL)); // Inicializamos a xeración de números aleatorios co tempo actual
        clock_t inicio=-1, fin=-1; // Variables para medir o tempo de execución


        for (n = tam_inicial; n <= tam_final; n += paso) { //Comezamos a iteración sobre os tamaños de vector desde tam_inicial ata tam_final
            int *vector = (int *) malloc(n * sizeof(int)); // Reservamos memoria para o vector
            if (vector == NULL) { // Comprobamos que se reservou correctamente a memoria
                printf("Erro ao reservar memoria para n = %d\n", n);
                continue; // Se non se pode reservar memoria, continuamos co seguinte tamaño
            }

            switch (tipoExperimento){
                case 1: // Busca de pares

                    int sumaBuscada;

                    if (n == tam_inicial) {  // Preguntamos só ao comezo do primeiro ciclo
                        printf("\nIntroduce a suma que queres buscar nos pares: ");
                        scanf("%d", &sumaBuscada); // Pedimos a suma por pantalla
                    }

                    inicializaVectorRand(vector, 100); // Inicializamos o vector con números aleatorios
            
                    // Medimos o tempo de execución para a busca de pares
                    inicio = clock(); // Comezamos a medir o tempo
                    int totalPares = buscaPares(vector, sumaBuscada); // Buscamos os pares que suman 100
                    fin = clock(); // Finalizamos a medición do tempo
                    
                    printf("\nn = %d\tPares = %d\tTempo = %.4lf segundos\n", n, totalPares, (fin-inicio)/(double)CLOCKS_PER_SEC);
                    fprintf(fPares, "%d\t%.4lf\n", n, (fin-inicio)/(double)CLOCKS_PER_SEC);
                    
                    break;

                case 2: // Ordenación por Quicksort
                    inicializaVectorRand(vector, 10000); // Inicializamos o vector con números aleatorios entre 0 e 10000

                    inicio = clock();
                    quicksort(vector, 0, n - 1); // Ordenamos o vector
                    fin = clock();

                    printf("\nn = %d\t TempoQuick = %.4lf segundos\n", n, (fin-inicio)/(double)CLOCKS_PER_SEC);
                    fprintf(fQuick, "%d\t%.4lf\n", n, (fin-inicio)/(double)CLOCKS_PER_SEC);

                    break;
                
                case 3: // Ordenación por Inserción
                    inicializaVectorRand(vector, 10000);  // Inicializamos o vector
                    
                    inicio = clock();
                    insercion(vector);  // Realizamos a ordenación por inserción
                    fin = clock();

                    printf("\nn = %d\tTempoInser = %.4lf segundos\n", n, (fin-inicio)/(double)CLOCKS_PER_SEC);
                    fprintf(fInser, "%d\t%.4lf\n", n, (fin-inicio)/(double)CLOCKS_PER_SEC);  // Escribimos o tempo no ficheiro

                    break;

                case 4:
                    // Pechamos os ficheiros
                    fclose(fPares);
                    fclose(fQuick);
                    fclose(fInser);
                    printf("Experimento completado. Tempo gardado en .txt\n");
                    break;
                
                default:
                    printf("Opción non válida. Por favor, escolla 1, 2 ou 3.\n");
                    break;
            }
            free(vector); // Liberamos a memoria reservada para o vector
        }
    } while (tipoExperimento != '4');
    return EXIT_SUCCESS;
}