#include <stdio.h>
#include <stdlib.h>

int n; //establecemos n como variable global (tamaño do vector) para que todas as funcións poidan acceder a ela.


/* Función para inicializar un vector con números aleatorios*/
void inicializaVectorRand(int *vector, int rango){
    
    for (int i = 0; i < n; i++) { //Debemos encher o vector con numeros aleatorios
        vector[i] = rand() % (rango + 1); // rand()% (rango +1) devolve un número entre 0 e 100 ou 10000
    }
}

/*Función que conta cantos pares de elementos suman a cantidade buscada*/
int buscaPares(int *vector, int sumaBuscada){
    int contador = 0; // Contador para almacenar o número de pares atopados

    // Recorremos o vector para atopar os pares
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (vector[i] + vector[j] == sumaBuscada) { // Se a suma dos dous elementos é a que buscamos, aumentamos o contador
                printf("\nPar: %d + %d = %d\n", vector[i], vector[j], sumaBuscada);
                contador++;
            }
        }
    }
    printf("\nNúmero total de pares atopados é %d\n", contador); // Imprimimos o número total de pares atopados
    return contador; // Devolvemos o número total de pares atopados
}

/*Función para intercambiar dous elementos*/
void intercambiar(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

/*Función para dividir o vector segundo a posición do pivote*/
int particion(int vector[], int inicio, int fin) {
    int pivote = vector[fin];         // Escollemos como pivote o último elemento
    int i = inicio - 1;            // Índice do menor elemento

    for (int j = inicio; j < fin; j++) {
        if (vector[j] < pivote) {     // Comparamos para ver se o elemento actual é menor que o pivote
            i++;
            intercambiar(&vector[i], &vector[j]);  // Intercambiámolo con vector[i]
        }
    }
    // Unha vez finalizado con todos os elementos colocamos o pivote na súa posición correcta (no medio), deixando á esquerda os menores e á dereita os maiores
    intercambiar(&vector[i + 1], &vector[fin]);
    return (i + 1);// Devolvemos a posición do pivote
}

/*Función quicksort*/
void quicksort(int vector[], int inicio, int fin) {
    if (inicio < fin) {
        int indice_pivote = particion(vector, inicio, fin); // Obtemos o índice onde o pivote está ben colocado

        // Ordenamos recursivamente as dúas metades do vector
        quicksort(vector, inicio, indice_pivote - 1); // Parte esquerda
        quicksort(vector, indice_pivote + 1, fin);    // Parte dereita
    }
}

/* Función de ordenación por inserción*/
void insercion(int vector[]) {
    for (int i = 1; i < n; i++) {// Empezamos no segundo elemento (índice 1) porque o primeiro xa está "ordenado"
        int insert = vector[i];  // Elemento a insertar na parte ordenada
        int indice = i - 1;       // Índice para percorrer os elementos ordenados

        // Desplazar os elementos maiores que a insert unha posición á dereita
        while (indice >= 0 && vector[indice] > insert) {
            vector[indice + 1] = vector[indice];
            indice--;  // Continuamos co seguinte elemento maior
        }
        
        vector[indice + 1] = insert; // Colocamos o elemento a insertar na súa posición correcta
    }
}