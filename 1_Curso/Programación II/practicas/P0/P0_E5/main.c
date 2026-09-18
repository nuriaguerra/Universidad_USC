/*Implementa un programa para realizar la raíz cuadrada de cada uno de los elementos de un array a: int
a[4]; de modo que el vector raíz c se calcule mediante la función sqrt(). Puedes usar como base la
función sqrt utilizada en el ejercicio 3.
Ejecuta paso a paso el programa, visualizando en todo momento las variables, y observando cómo se
modifican las componentes de los arrays.
a) Utilizando el panel “Watch”, visualiza las siguientes expresiones, que indican la dirección de memoria
de los respectivos elementos del array: &a[0] &a[1] &a[2] &a[3].

 &a[0] = 0x7fffffffdbe0
 &a[1] = 0x7fffffffdbe4
 &a[2] = 0x7fffffffdbe8
 &a[3] = 0x7fffffffdbec

b) ¿Cuál es el mayor y cuál el menor? Calcula la diferencia entre las direcciones de dos elementos
consecutivos. Trata de justificar los resultados.
 O maior valor é &a[3] = 0x7fffffffdbec e o menor é &a[0] = 0x7fffffffdbe0; estos dous valores están separados por 12 bytes.
 Cada par de direcións consecutivas están separadas por 4 bytes que é o que ocupa un int en memoria, tipo de número do que está formado o vector.
 Polo que ten coherencia que sairan estes resultados.

Las respuestas a los apartados a) y b) deben insertarse como comentarios en las primeras líneas del archivo main.c del
Ejercicio 5.*/

#include <stdio.h>
#include <stdlib.h>
#include "operaciones.h"
#define TAMAÑO 4

int main(int argc, char** argv){
    int a[TAMAÑO];
    double c[TAMAÑO];

    if (argc == 1){
        printf ("Introduce 4 números enteiros\n");
        for (int i=0; i<TAMAÑO; i++){
            printf("Elemento %d:", i+1);
            scanf("%d", &a[i]);
        }
    } else if (argc ==TAMAÑO+1){
        for (int i=0; i<TAMAÑO; i++){
            a[i]=atoi (argv[i+1]);
        }
    } else{
        printf("Produciuse un erro, débense engadir 4 enteiros");
        return 1;
    }
    //Calcular a raiz cadrada de cada elemento de "a" e almacenalo en "c"
    for(int i=0; i<TAMAÑO; i++){
        if(a[i]>=0){
            c[i] = sqrt(a[i]);
            printf ("c[%d]= %f\n", i, c[i]);
        }else{
            printf("c[%d]= Non existe por ser un número negativo\n", i);
        }
    }

    return (EXIT_SUCCESS); 
}