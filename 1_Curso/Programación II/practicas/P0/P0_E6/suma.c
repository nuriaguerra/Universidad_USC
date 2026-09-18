
#include "matriz.h"

matriz* suma(matriz *M1, matriz *M2) {
    matriz *aux = 0;
    int i, k;

    if (M1 != 0 && M2 != 0) {
        if (M1->filas != M2->filas || M1->columnas != M2->columnas) {
            printf("El numero de filas y columnas deben ser iguales\n");
            return aux;
        }
        aux = crearMatriz(M1->filas, M1->columnas);
        for (i = 0; i < aux->filas; i++)
            for (k = 0; k < aux->columnas; k++) //non podemos poñer dous for que percorran as filas, polo cal unha delas debe recorrer as columnas
        //cambiamos for (k = 0; k < aux->filas; k++) por for (k = 0; k < aux->columnas; k++))
                *(aux->datos + i * aux->columnas + k) = *(M1->datos + i * M1->columnas + k) + *(M2->datos + i * M2->columnas + k);
                /*Debemos cambiar *(M2->datos + i * M1->columnas + (k - 1)) por *(M1->datos + i * M1->columnas + (k - 1)) xa que M2->datos aparecería dúas veces, ademais que estamos manexando M1->columnas
                debemos cambiar, tamén (k-1) por k; quedando (aux->datos + i * aux->columnas + k) = *(M1->datos + i * M1->columnas + k) + *(M2->datos + i * M2->columnas + k) en lugar de 
                (aux->datos + i * aux->columnas + (k - 1)) = *(M1->datos + i * M1->columnas + (k - 1)) + *(M2->datos + i * M2->columnas + (k - 1)); xa que se k = 0,
                entón k - 1 = -1, o cal acede a memoria fora dos límites do array.*/
        return aux;
    } else{ //fai falta un { } porque metemos máis dunha linea para executar
        printf("Alguna de las matrices no existe\n");
        return aux; //debemos engadir return aux, xa que precisa retornar unha matriz xa que non é unha función void
    }
}

