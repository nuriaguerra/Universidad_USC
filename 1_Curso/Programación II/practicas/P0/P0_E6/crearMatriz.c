#include "matriz.h"

matriz* crearMatriz(int filas, int columnas) {
    int i;
    matriz *mat = 0;

    if (filas <= 0 || columnas <= 0)
    //poderíase engadir un printf que advirta que estanse metendo datos non correctos para crear a matriz
        return 0;

    mat = (matriz*) malloc(sizeof (matriz));

    if (mat != 0) {
        mat->filas = filas;
        mat->columnas = columnas;
        mat->datos = (float*) malloc(filas * columnas * sizeof (float)); 
        //cambiamos (float*) malloc(filas * filas * sizeof (float)); por (float*) malloc(filas * columnas* sizeof (float)) xa que é a dimensión da matriz
        
        for (i = 0; i < filas * columnas; i++) { //cambiamos for (i = 0; i < filas * filas; i++) por for (i = 0; i < filas * columnas; i++) xa que é a dimensión da matriz
            *((mat->datos) + i) = 0;
        }
    } else
        printf("Error en la reserva de memoria para la matriz\n");

    return mat;
}
