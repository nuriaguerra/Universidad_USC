#include <stdio.h>
#include <stdlib.h>
#include <math.h>


/*Repetir o exercicio anterior tendo en conta que cada termo da serie pode
 *obterse a partires do termo anterior cunha simple multiplicación.
 *Facendo uso dese feito, pódese construír un programa máis eficiente computacionalmente caso anterior:*/

int main(int argc, char** argv){

    int n,i;
    double p,s=0;
    i=100;

    for (p=1;n<=i;n++) {
        s=s+p;
        p=p*(1.0/2);
    }
    printf("O resultado e: %f",s);
    return (EXIT_SUCCESS);
}
