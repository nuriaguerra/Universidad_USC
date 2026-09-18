/* 
 * File:   main.c
 * Author: alberto
 *
 * Created on 9 de marzo de 2010, 10:46
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>


/*
unsigned long fibonacciRecursivo(unsigned char n){

    if (n>1)
        return fibonacciRecursivo(n-1)+fibonacciRecursivo(n-2);
    else
        return (unsigned long)1;
}*/

unsigned long fibonacciIterativo(unsigned char n){

    unsigned long a=1, b=1, c=-1, k=-1;
    for (k=2; k<=n; k++){
        c=a+b;
        a=b;
        b=c;
    }
    return b;
} //Cambiamos a implementación recursiva por unha iterativa
//Esta implementación é moito máis eficiente, sendo os tempos de execución constantes e nulos, mentres que a recursiva ten un tempo de execución mais alto e crece a medida que n aumenta

/*
 * 
 */
int main(int argc, char** argv) {

clock_t inicio=-1, fin=-1;
unsigned long f; //El mayor rango de representación en enteros positivos
unsigned char n; //El menor rango de representación en enteros positivos

FILE *fp;

fp=fopen("tiemposFibonacciRecursivoo.txt", "w"); //Fichero para los datos de salida

for(n=0; n<60; n++){ //Los 45 primeros términos de la sucesión
    inicio=clock(); //TOMAMOS LA PRIMERA REFERENCIA
/* AQUÍ IRÍA EL CONJUNTO DE INSTRUCCIONES QUE QUEREMOS MEDIR */
    
    f=fibonacciIterativo(n); //cambiamos a función fibonacciRecursivo(n) para poder aplicar o método iterativo

    fin=clock(); //TOMAMOS LA SEGUNDA REFERENCIA
//IMPRIMIMOS EL RESULTADO
    printf("n:%u\tf(n):%u\tini.:%u\tfin:%d\ttiempo:%.4lf\n", n, f, fin, inicio, (fin-inicio)/(double)CLOCKS_PER_SEC);
    fprintf(fp, "%u\t%.4lf\n", n, (fin-inicio)/(double)CLOCKS_PER_SEC); //Salida de los datos n, t(n) a fichero
}
fclose(fp);
return (EXIT_SUCCESS);
}

