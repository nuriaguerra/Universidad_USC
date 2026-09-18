#include <stdio.h>
#include <stdlib.h>

/*Escribir un programa que pida dous valores enteiros positivos, calcule a división enteira e o resto, e
amose o resultado por pantalla.*/

int main (int argc, char** argv)
{
    int a;
    int b;
    printf ("Introduce o primeiro enteiro:");
    scanf( "%d", &a);
    printf ("Introduce o segundo enteiro:" );
    scanf("%d", &b);

    int q;
    int r;
    q = a / b;
    r = a % b;
    printf ("El valor de q es:");
    printf ("%d\n", q);
    printf ("El valor de r es:");
    printf ("%d",r);
    return (EXIT_SUCCESS);
}