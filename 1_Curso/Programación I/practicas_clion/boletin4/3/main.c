#include <stdio.h>
#include <stdbool.h>
int main(void) {
    int vector[256],ordenado[256],aux[256];
    int tamaño,sube,sum;

//LEER TAMAÑO
    printf("Introduzca la cantidad de enteros a ordenar:");
    scanf("%d",&tamaño);

//LEER ELEMENTOS
    for(int i=0;i<tamaño;i++) {
        printf("Elemento %d: ",i);
        scanf("%d",&vector[i]);
        ordenado[i] = vector[i];
        aux[i] = vector[i];
    }
//IMPRIMIR VECTOR
    printf("Vector:\n(");
    for(int i=0;i<tamaño;i++){
        printf(" %d,",vector[i]);
    }
    printf(")\n");

//BUBLE SORT
    while(sum<tamaño){

        for (int i = 0; i < tamaño;i++) {
            aux[i] = ordenado[i];
        }

        for (int i = 0; i < (tamaño-1); i++) {
            if (ordenado[i] > ordenado[i+1]) {
                printf("Cambio hecho: Elemento %d (%d) -> Elemento %d (%d) \n",i,ordenado[i],i+1,ordenado[i+1]);
                sube = ordenado[i];
                ordenado[i] = ordenado[i+1];
                ordenado[i+1] = sube;
                printf("Proceso:\n(");
                for(int j=0;j<tamaño;j++){
                    printf(" %d,",ordenado[j]);
                }
                printf(")\n");
                sum=0;
            }
            else {
                sum+=1;
            }

        }

    }
//IMPRIMIR VECTOR ORDENADO
    printf("Ordenado:\n(");
    for(int i=0;i<tamaño;i++){
        printf(" %d,",ordenado[i]);
    }
    printf(")");


    return 0;
}
