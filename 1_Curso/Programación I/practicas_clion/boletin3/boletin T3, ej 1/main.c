#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
    /*Escribir un programa para a seguinte función real definida por partes:
     *o programa debe pedir o valor da variable x para o que se fará o cálculo.
     *Tede en conta que a función non está definida para valores menores ca -1,
     *nin maiores ca 4. Implementar a estrutura de control selectivo máis eficiente posible.*/

    float x;
    float valor;

    printf ("Introduce un valor de x:");
    scanf ("%f", &x);

    if (x<-1)
        printf ("ERROR");
    else if (-1<=x && x<1)
        valor = pow (x,2); /*pow se utiliza para elevar, primero se coloca la base y separado por una coma el exponente*/
    else if (1<=x && x<2)
        valor = (2 * x) - 1;
    else if (2<=x && x<=4)
        valor = - 2 * (x - 2.5) * (x - 2.5) + 3.5;
    else if (x>4)
        printf ("ERROR");
    printf ("Valor = %f", valor);
    return (EXIT_SUCCESS);
}
