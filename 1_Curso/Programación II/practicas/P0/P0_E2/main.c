#include <stdio.h>
#include <stdlib.h>

int main (int argc, char** argv){

    int a=-1, b=-1, c=-1;
    printf("Buenas tardes. Digame dos numeros:");
    scanf("%d %d", &a, &b);
    c = a + b;
    printf("\n%d + %d = %d\n", a, b, c);

    return (EXIT_SUCCESS);
}

/*Sobre el ejemplo anterior, ejecuta el programa visualizando el valor de cada variable. Completa la tabla siguiente,
anotando los valores de las diferentes variables ANTES de la ejecución de las líneas respectivas:
LÍNEA a       b       c
6     32767   -8960   32767
7     -1      -1      -1
8     -1      -1      -1
9      4       5      -1
Justifica en todo momento los resultados en función de la sentencia que se está ejecutando en cada instante. */