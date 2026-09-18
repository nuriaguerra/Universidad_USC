#include "matriz.h"

float obtenerElemento(int fila, int columna, matriz *M) {
    float x; //cambiamos o tipo de dato da variable x dun int x a un float x, xa que no main débenos devolver un float

    if (M != 0) {
        if ((fila < 0 || fila >= M->filas) || (columna < 0 || columna >= M->columnas)) { 
            //Debemos engadir dous maior igual que, tanto nas filas coma nas columnas, xa que asegura que a fila/columna estea no rango válido da matriz (de 0 a M->filas-1).
            //Cambiamos if ((fila < 0 || fila > M->filas) || (columna < 0 || columna > M->columnas)) por if ((fila < 0 || fila >= M->filas) || (columna < 0 || columna >= M->columnas))
            printf("Ese elemento no existe\n");
            return 0;
        }
        x=*((M->datos) + fila * M->columnas + columna);
        return x; //poderíase prescindir desta variable colocando a expresión anterior directamente no return
    } else { //fai falta un { } porque metemos máis dunha linea para executar
        printf("La matriz no existe\n");
        return 0; //necesitamos un return no caso de que M=0, por tratarse dunha función float
    }
}
