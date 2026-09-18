#include <stdio.h>
#include <string.h>

/*Escribir un programa que lea unha palabra e que nos diga cantas letras ten. Para calcular o número
de caracteres podedes usar a funcion strlen(), definida en string.h, á que lle temos que pasar a
cadea de caracteres que contén a palabra. Imprimide unha mensaxe na que apareza a palabra e o
número de letras que contén*/

int main(int argc, char** argv)
{
    char palabra [200];
    printf ("Introducir unha palabra:");
    scanf ("%s", palabra);

    printf ("Numero de letras de la palabra:");
    printf ("%d", strlen(palabra)); // con strlen() hay que poner #include <string.h>
    return 0;
}
