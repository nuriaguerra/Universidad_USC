#include <stdio.h>
#include <stdlib.h>
#include <math.h>
/*Escribir un programa que, usando unha estructura de control repetitivo,
 *calcule o valor da seguinte serie incluíndo como último termo o
 *correspondente a n=100:*/


int main(int argc, char** argv) {

    double p, s=0;
    int i, n;
    i=100;

    for (int n = 0; n <= i; n++) {
        p= 1.0 / (pow(2,n)); /*con pow hay que añadir #include <math.h>*/
        s=s+p;
    }
    printf ("El resultado es: %f\n", s);
    return (EXIT_SUCCESS); /*Al añadir EXIT_SUCCESS hay que añadir al principio #include <stdlib.h>*/
}
