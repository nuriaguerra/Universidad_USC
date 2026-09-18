#include <stdio.h>

/*Escribir un programa que a partir dun vector de enteiros calquera,
 *determine dunha soa pasada os valores máximo e mínimo e cantas veces se repite cada un deles.*/

int main(int argc, char** argv) {

    int i;
    int n; //n son o número de elementos que vai ter o vector
    printf ("introduza a lonxitude do vector:");
    scanf("%d",&n);

    int vec[n];
    printf("introduza os valores do vector:");
    for(i=0;i<n;i++) { //partiendo del primer elemento (pos 0), siendo la posicion menor que la longitud, sumamos
        scanf("%d",&vec[i]);
    }
    int max=vec[0]; //definimos o elemento máximo como o da posicion 0
    int min=vec[0];
    int contador_max=1, contador_min=1;

    for (i=1;i<n;i++) {
        if (vec[i]>max) {
            max=vec[i];
            contador_max = 1; //reiniciamos el contador del máximo porque el max cambia
        }
        else if (vec[i]==max){
            contador_max++; //si es igual al máximo, este incrementa su valor
        }
        if (vec[i]<min) {
            min=vec[i];
            contador_min=1;
        }
        else if (vec[i]==min){
            contador_min++;
        }
    }
    printf("el valor máximo es: %d y se repite %d veces\n", max, contador_max);
    printf("el valor minimo es: %d y se repite %d veces\n", min, contador_min);

    return 0;
}
