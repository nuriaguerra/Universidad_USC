#include <stdio.h>
#include <stdlib.h>

/*Escribir un programa que pida como dato un ano e que despois
 *imprima se é bisesto ou non. Un ano é bisesto se cumpre algunha
 *destas condición: (1) é divisible entre 4 pero non o é entre 100,
 *ou (2) se é divisible entre 400.*/

int main(int argc, char** argv) {

    int año;

    printf("Introduza un ano:");
    scanf ("%d", &año);

    if (año%4==0 && año%100!=0) /*póñense dous ámpersons, non se pode poñer un só
        ou dúas comparacións seguidas. O != indica que é distinto de... */
        printf ("O ano e bisiesto");
    else if (año%400==0)
        printf ("O ano e bisiesto");
    else /*si no es ninguno de los casos anterores, entonces...*/
        printf ("O ano non e bisiesto");
    return (EXIT_SUCCESS);
}
