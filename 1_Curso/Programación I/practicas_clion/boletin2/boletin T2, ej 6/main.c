#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/*Escribir un programa que realice o redondeo dun valor real ao enteiro máis próximo. Hai que incluír
a cabeceira math.h onde están definidas as funcións matemáticas. Probar coas funcións floor() {truncamiento hacia abajo},
ceil() {truncamento hacia arriba} e round() {redondeo} , e ver como se comportan con positivos e con negativos*/

int main(int argc, char** argv)
{
    float numero;
    printf ("Introduce un valor real para redondear:");
    scanf("%f", &numero);

    float redondeado;
    redondeado = roundf (numero);
    printf ("Redondeo del valor real:");
    printf ("%f", redondeado);
    return (EXIT_SUCCESS);

}
