/*Escribir un programa que declare e inicie (con calquera valor que queirades) tres variables: unha de
tipo float, outra de tipo int, e outra de tipo char. O voso programa entón terá que imprimir o
enderezo asociado a cada variable e o valor almacenado en cada unha deles. Utilizar o
especificador de formato "%p" para imprimir os enderezos en notación hexadecimal (veredes
enderezos do tipo: 0xbfe55918, onde os caracteres iniciais 0x indican notación hexadecimal e o
resto dos díxitos dan o enderezo en base 16). É posible distinguir o tipo de dato a partires do valor
do enderezo impreso? Se lle sumamos 1 a eses enderezos de memoria, que resultados obtemos e
por que?
Os punteiros son variables que almacenan enderezos de memoria. Creade agora dous punteiros de
tipo int* e float*. Asignádelle ao punteiro int* o enderezo de memoria da variable int, e ao float* o
enderezo da variable de tipo float, e imprimide con printf os valores accedidos mediante eses
punteiros. Repetide a operación pero agora asignando a int* o enderezo da variable tipo float, e a
float* o enderezo da variable tipo int. Por que se obteñen valores distintos aos anteriores?*/

#include <stdio.h>

int main() {
    int a=4;
    float b=2.86;
    char c='a';

    printf("O enderezo de memoria do enteiro e %p, e o seu valor e %d\n", &a, a);
    printf("O enderezo de memoria do real e %p, e o seu valor e %.2f\n", &b, b);
    printf("O enderezo de memoria do caracter e %p, e o seu valor e %c\n", &c, c);

    printf("\nO enderezo de memoria do enteiro +1 e %p, e o seu valor e %d\n", (&a+1), a);
    printf("O enderezo de memoria do real +1 e %p, e o seu valor e %.2f\n", (&b+1), b);
    printf("O enderezo de memoria do caracter +1 e %p, e o seu valor e %c\n", (&c+1), c);

    int*ptr_int= &a;
    float*ptr_float= &b;

    printf("\nO valor do punteiro a enteiro %d\n", *ptr_int);
    printf("O valor do punteiro a real %.2f\n", *ptr_float);

    int *ptr= &b;
    float *ptf= &a;

    printf("\nO valor do punteiro a real (a partir de enteiro) %.2f\n", ptr);
    printf("O valor do punteiro a enteiro (a partir de real) %.d\n", ptf);




    return 0;
}


/*
#include <stdio.h>

int main() {
    // Declaración e inicialización das variables
    float f = 3.14;
    int i = 42;
    char c = 'A';

    // Impresión dos enderezos e valores das variables
    printf("Enderezo de f: %p, Valor de f: %.2f\n", &f, f);
    //(void*) es un puntero genérico, un puntero que no tiene un tipo específico asociado. (void*)&i, i);
    ////De esta forma tratamos el puntero &i como un puntero genérico, evitando así posibles advertencias
    printf("Enderezo de i: %p, Valor de i: %d\n", &i, i);
    printf("Enderezo de c: %p, Valor de c: %c\n", &c, c);

    // Sumamos 1 aos enderezos e imprimimos novamente
    printf("\nEnderezo de f + 1: %p\n", (&f + 1));
    printf("Enderezo de i + 1: %p\n", (&i + 1));
    printf("Enderezo de c + 1: %p\n", (&c + 1));

    // Creación de punteiros
    int* ptr_int = &i;
    float* ptr_float = &f;

    // Acceso aos valores mediante os punteiros
    printf("\nValor de i accedido a traves de ptr_int: %d\n", *ptr_int);
    printf("Valor de f accedido a traves de ptr_float: %.2f\n", *ptr_float);

    // Operacións con punteiros incorrectos
    ptr_int = (int*)&f;  // Asignamos a int* o enderezo de float
    ptr_float = (float*)&i;  // Asignamos a float* o enderezo de int

    // Intentamos acceder aos valores a través dos punteiros incorrectos
    printf("\nValor accedido a traves de ptr_int (con enderezo de f): %d\n", *ptr_int);
    printf("Valor accedido a traves de ptr_float (con enderezo de i): %.2f\n", *ptr_float);

    return 0;
}
*/