#include "matriz.h"

matriz* producto(matriz *M1, matriz *M2) {
    matriz *aux = 0;
    int i, k, l;
    if (M1 != 0 && M2 != 0) {
        if (M1->columnas != M2->filas) { //cámbiase if (M1->filas != M2->columnas) por if (M1->columnas != M2->filas)
        //este erro débese a que para realizar a multiplicación de dúas matrices o número de columnas da primeira matriz debe ser igual ao número de filas da segunda
            printf("El numero de columnas de la primera matriz y de filas de la segunda deben ser iguales\n");
            return aux;
        }

        aux = crearMatriz(M1->filas, M2->columnas);
        for (i = 0; i < M1->filas; i++)
            for (k = 0; k < M2->columnas; k++) {
                *(aux->datos + i * M2->columnas + k) = 0;
                for (l = 0; l < M1->columnas; l++) {
                    *(aux->datos + i * M2->columnas + k) += *(M1->datos + i * M1->columnas + l) * *(M2->datos + l * M2->columnas + k);
                }
            }

        return aux;
    } else { //fai falta un { } porque metemos máis dunha linea para executar
        printf("Alguna de las matrices no existe\n");
        return aux; //falta un return aux xa que non se trata dunha función void e debe devolver un valor sempre
    }
}
