#include <stdio.h>
#include <stdlib.h>
int maximo(int vec[],int len)
{
    int max = vec[0];
    for (int i = 0; i < len; i++) {
        if (vec[i] > max){
            max = vec[i];
        }
    }
    return max;
}

int minimo(int vec[],int len)
{
    int min = vec[0];
    for (int i = 0; i < len; i++) {
        if (vec[i] < min){
            min = vec[i];
        }
    }
    return min;
}

int media(int vec[],int len)
{   int med = 0;
    for (int i = 0; i < len; i++) {
        med += vec[i];
    }
    med = med / len;
    return med;
}

int main(void) {
    int elem;
    int empleado=0;
    int disponible=10;
    int op;
    int resultado;

    FILE* entrada = fopen("C:/Users/lucas/CLionProjects/tema4/boletin4/5/entrada.txt", "r");
    FILE *salida = fopen("C:/Users/lucas/CLionProjects/tema4/boletin4/5/salida.txt", "w");
    if (entrada == NULL) {
        printf("Erro na apertura do arquivo!\n");
    }
    int *vector = (int*) malloc(sizeof(int));

    if (vector == NULL) {
        printf("Error al reservar memoria.\n");
        fclose(entrada);
        return 1;
    }

    while (fscanf(entrada, "%d", &elem) == 1) {
        if (empleado >= disponible) {
            disponible *= 2;
            int *nuevoVector = (int*) realloc(vector, disponible * sizeof(int));
            if (nuevoVector == NULL) {
                printf("Error al aumentar el espacio disponible del vector.\n");
                fclose(entrada);
                return 1;
            }
            vector = nuevoVector;
        }
        vector[empleado] = elem;
        empleado++;
    }

    fclose(entrada);
    printf("Vector guardado:\n ( ");
    for (int i = 0; i < empleado; i++) {
        printf(" %d ", vector[i]);
    }
    printf(")\n");
    printf("Elige que quieres realizar:\n0-Maximo\n1-Minimo\n2-Media\n");
    do {
        scanf("%d",&op);
        if(op==0) {
            resultado=maximo(vector,empleado);
        }
        if(op==1) {
            resultado=minimo(vector,empleado);
        }
        if(op==2) {
            resultado=media(vector,empleado);
        }
        if (op!=0 && op!=1 && op!=2){
            printf("Operacion invalida");
        }
    }while(op!=0 && op!=1 && op!=2);
    printf("Resultado = %d\n", resultado);
    fprintf(salida, "%d",resultado);

    return 0;
}
