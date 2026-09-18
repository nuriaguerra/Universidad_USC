#include <math.h>
#include <stdio.h>
#define pi 3.14159265358979323846

/*Escribir un programa que calcule o valor do seno dun ángulo x (radiáns)
 *tendo en conta a expresión do valor do seno como serie infinita:
Como o algoritmo ten que rematar nun número de pasos finito, o cálculo só pode ser aproximado
empregando un número finito de termos da serie. O programa debe ler o valor de dous parámetros:
x (ángulo en radiáns) e precisión (valor positivo menor ca 1). En cada iteración do bucle irase
sumando un novo termo da serie, ata que o valor absoluto do novo termo incorporado á serie sexa
menor que precisión. Ter en conta que o termo n-ésimo da serie (con numerador xn) pode calcularse
de xeito eficiente a partir do valor do termo previo (con numerador xn-2) :*/

int main (int argc, char** argv) {

    float precision,rad, seno,termo, signo;
    int n;

    printf("Introduza o valor do angulo x en radians sobre o que se quere facer o seno:");
    scanf("%f", &rad);
    printf ("Escribe un numero que indique a precision do calculo. Debe ser maior a cero e menor a 1:");
    scanf ("%f", &precision);

    seno = 0.0;
    termo = rad;
    n=1;
    signo=-1.0;

    if (precision <=0.0 || precision > 1) {
        printf ("Valor de precision incorrecto");
    }
    else {
        while (fabs(termo) >= precision) { //mentres o valor absoluto do termo sexa maior ou igual ca precisión...
            /*primeiro queremos establecer queo seno sexa 0. A partir da expresion eficiente do termo,
conseguimos o seno, ya que a medida que intere, el termo irá cambiando. Esto solo seguirá mientras se cumpla la condicion del while.*/

            seno = seno + termo;
            n=n+2; //denominador vai sumando dous a dous ao para ao seguinte
            termo = -1.0 *rad*rad/(n*(n-1))*termo; //lo que falla es el *termo ya que termo no puede representar el termo anterior como dice el boletín porque no divide entre n.
        }
    }
    printf ("O valor aproximado do seno pedido e: %f", seno);

    return 0;
}
