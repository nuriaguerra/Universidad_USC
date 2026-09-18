#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

/*Escribir un programa que pida unha letra por teclado e que imprima por pantalla a súa maiúscula.
Hai que incluír o ficheiro cabeceira ctype.h onde está definida a función toupper() que devolve o
caracter correspondente á maiúscula da letra que se lle pasa como argumento.*/

int main(int argc, char** argv)
{
    char minuscula;
    printf ("Introduce unha letra minuscula:");
    scanf ("%c", &minuscula);

    char mayuscula;
    mayuscula = toupper (minuscula);
    printf ("%c", mayuscula);
    return (EXIT_SUCCESS);
}
