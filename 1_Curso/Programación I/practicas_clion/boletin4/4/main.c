#include <stdio.h>

void maximo(int vec[],int len)
{
    int max = vec[0];
    for (int i = 0; i < len; i++) {
        if (vec[i] > max){
            max = vec[i];
        }
    }
    printf("Maximo: %d\n", max);
}

void minimo(int vec[],int len)
{
    int min = vec[0];
    for (int i = 0; i < len; i++) {
        if (vec[i] < min){
            min = vec[i];
        }
    }
    printf("Minimo: %d\n", min);
}

void media(int vec[],int len)
{   double med;
    for (int i = 0; i < len; i++) {
        med += vec[i];
    }
    med = med / len;
    printf("Media: %lf\n", med);
}
int main(void) {
    int len,op;
    printf("Largo del vector:");
    scanf("%d",&len);
    int vec[len];
    for (int i = 0; i < len; i++) {
        printf("Elemento %d: ",i);
        scanf("%d",&vec[i]);
    }
    printf("Vector guardado.");
    printf("Elige que quieres realizar:\n0-Maximo\n1-Minimo\n2-Media\n");
    do {
        scanf("%d",&op);
        if(op==0) {
            maximo(vec,len);
        }
        if(op==1) {
            minimo(vec,len);
        }
        if(op==2) {
            media(vec,len);
        }
        if (op!=0 && op!=1 && op!=2){
        printf("Operacion invalida");
        }
    }while(op!=0 && op!=1 && op!=2);
    return 0;
}
