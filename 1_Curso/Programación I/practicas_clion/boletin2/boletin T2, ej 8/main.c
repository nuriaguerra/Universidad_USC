#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*Repetir o exercicio anterior, pero agora para o caso dunha frase. Aquí a diferenza está na función
de lectura; lembrade que a función scanf() por defecto considera tamén ao espazo en branco como
delimitador de cadea. Polo tanto tedes que empregar ou outro especificador de formato, ou ben
outra función diferente.*/

int main(int argc, char** argv)
{
    /*int letras*/
    char frase [200];
    printf ("Introducir unha frase:");
    gets (frase);

/* Con scanf("%*c%[^\n]", variable) deja un máximo de 2 espacios y solo cuenta uno de ellos como un carácter
 * (a parte de las letras); por otro lado, con scanf("%[^\n]s", variable) deja un máximo de dos espacios y cuenta ambos
 * como carácteres (a parte de las letras).*/

    printf ("A lonxitude da frase:%d", strlen(frase));

    /*serviría poñer printf ("A lonxitude da frase: %d", strlen (frase)); neste último parágrafo.*/
    return (EXIT_SUCCESS);
}
