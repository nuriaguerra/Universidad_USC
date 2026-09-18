#ifndef EXPERIMENTOS_H
#define EXPERIMENTOS_H

int n; // Variable global para almacenar o tamaño do vector

void inicializaVectorRand(int *vector, int rango); //inicializar un vector con números aleatorios
int buscaPares(int *vector, int sumaBuscada); //contar o numero de pares que suman a cantidade buscada
void intercambiar(int* a, int* b); //intercambiar dous elementos
int particion(int vector[], int inicio, int fin); //dividir o vector segundo a posición do pivote
void quicksort(int vector[], int inicio, int fin); //ordenar o vector con quicksort
void insercion(int vector[]); //ordenar o vector con inserción
#endif

