#include <stdio.h>

/*Escribir un programa que lea un carácter por teclado e imprima en pantalla o seu código ASCII.
Para iso haberá que executar a operación de lectura dun dato tipo carácter, despois executar unha
operación de escritura dun enteiro (función printf con especificador de formato “%d”), pasándolle a
variable onde se gardou o carácter anterior. Observar que, como un dato de tipo char se codifica
mediante un valor enteiro, podémolo manexar indistintamente como se fose un int ou un char.
*/

int main (int argc, char** argv)
{
    char caracter_1;
    printf ("introduce o teu caracter:");
    scanf("%c", &caracter_1);
    printf("%d", caracter_1);
    return;
}
