#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <tgmath.h>

/*Escribir un programa en C que lea unha palabra e que nos diga cantas vogais de cada tipo ten.
 *Empregar un bucle while para ir percorrendo os caracteres da palabra ata chegar ao carácter de fin de cadea,
 *e unha estrutura tipo switch para ir incrementando os contadores de cada tipo de vogal a medida que se van detectando.*/

#include <stdio.h>

int main() {
    char palabra [30];
    int a=0, e=0, i=0, o=0, u=0, x;

    printf("Ingresa unha palabra:");
    scanf("%s", palabra);


    while (palabra[x] != '\0') {
        switch (palabra [x]) {
            case 'a':
                case 'A': a++;
            break;
            case 'e':
                case 'E': e++;
            break;
            case 'i':
                case 'I': i++;
            break;
            case 'o':
                case 'O': o++;
            break;
            case 'u':
                case 'U': u++;
            break;
            default:
                break;
        }
        x++;
    }
    printf("O numero de A's e: %d", a);
    printf("\nO numero de E's e: %d", e);
    printf("\nO numero de I's e: %d", i);
    printf("\nO numero de O's e: %d", o);
    printf("\nO numero de U's e: %d", u);

    return 0;
}


/* \0 indica el final de la palabra
Para simplificarlo podríamos poner al principio del switck:
 * char letra = tolower(palabra[j]);
* switch (letra) {
            case 'a': a++
    Y no habría necesidad de poner letras mayusculas también.
 */
