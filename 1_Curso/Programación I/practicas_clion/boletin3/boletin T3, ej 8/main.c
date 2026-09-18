#include <stdio.h>

/*Implementar un programa para a realización de sumas e multiplicacións de matrices de tamaños menores o iguais a 3x3.
 *O programa debe pedir como datos: o tamaño de cada matriz, os elementos de cada matriz, e a operación a realizar.
 *Antes de realizar a operación pedida haberá que facer as seguintes comprobacións:
◦   Para o caso da suma: as dúas matrices deben ter idéntico tamaño.
◦   Para o caso da multiplicación:o número de columnas da primeira matriz debe ser igual ao número de filas da segunda matriz.
O programa debe amosar por pantalla o tamaño da matriz resultante e os seus elementos.
Para o caso da suma de dúas matrices A e B, os elementos da matriz resultante C cumprirán que:
cij = aij + bij.
No caso da multiplicación teremos que cij = ai1* b1j + ai2* b2j + ai3* b3j + ... ain* bnj .
Onde n corresponde con número de filas de columnas de A e o número de filas de B:

No caso da suma abonda con usar dous bucles, pero no caso da multiplicación van facer falta 3.
Probar o programa con: (1) par de matrices 3x3, e (2) unha matriz 3x3 e outra 3x2.*/


int main(int argc, char** argv) {
    int nfilas1, ncolumnas1, nfilas2, ncolumnas2; // Declaramos las variables para las dimensiones de las matrices
    int i, j, k; // dos variables recorren os elementos de cada matriz (contadores), por tratarse de matrices de 2 dimensiones (filas y columnas) y una más para el producto.
    char operacion; //aquí declararemos si el usuario quiere '+' o '*'

    // Paso 1: Pedimos al usuario el tamaño de la primera matriz (número de filas y columnas)
    //printf("Introduce el número de filas y columnas de la primera matriz: ");
    //scanf("%d %d", &filas1, &columnas1);  // Guardamos el número de filas y columnas de la primera matriz

    printf ("Introduza o numero de filas, menor ou igual a tres, da primeira matriz:\n");
    scanf("%d", &nfilas1);
    printf ("Introduza o numero de columnas, menor ou igual a tres, da primeira matriz:\n");
    scanf("%d", &ncolumnas1);

    // Paso 2: Pedimos al usuario el tamaño de la segunda matriz
    //printf("Introduce el número de filas y columnas de la segunda matriz: ");
    //scanf("%d %d", &filas2, &columnas2);  // Guardamos el número de filas y columnas de la segunda matriz

    printf ("Introduza o numero de filas, menor ou igual a tres, da segunda matriz:\n");
    scanf("%d", &nfilas2);
    printf ("Introduza o numero de columnas, menor ou igual a tres, da segunda matriz:\n");
    scanf("%d",&ncolumnas2);


    if (nfilas1>3 || ncolumnas1>3 || nfilas2>3 || ncolumnas2>3 || nfilas1<0 || ncolumnas1<0 || nfilas2<0 || ncolumnas2<0) {
        printf("MATRIZ NON VALIDA");
    }
    else {
        printf("Introduza a operacion a realizar, + para suma e * para multiplicacion:");
        scanf(" %c",&operacion); //Espacio antes de %c para que no lea el salto de línea anterior
        if (operacion!= '+' && operacion!= '*') {
            printf("Operacion invalida\n");
        }
        //introducimos los valores de cada uno de los elementos de ambas matrices tras haber comprobado que la dimension era válida
        else {
            int matriz1[nfilas1][ncolumnas1], matriz2[nfilas2][ncolumnas2], prodmatriz[nfilas1][ncolumnas2], summatriz[nfilas1][ncolumnas1];
            //Establezco la matriz 1 y 2, la matriz resultante de la multiplicacion, y la matriz resultante de la suma

            printf("Introduza os valores da primeira matriz:\n");
            for (i = 1; i <= nfilas1; i++) {
                for (j = 1; j <= ncolumnas1; j++) {
                    printf("Matriz1[%d][%d] = ", i, j);
                    scanf("%d", &matriz1[i][j]);
                }
            }
            printf("Introduza os valores da segunda matriz:\n");
            for (i = 1; i <= nfilas2; i++) {
                for (j = 1; j <= ncolumnas2; j++) {
                    printf("Matriz2[%d][%d] = ", i, j);
                    scanf("%d", &matriz2[i][j]);
                }
            }
            //compruebo que las matrices sean operables en la multiplicación
            if (operacion == '*' && ncolumnas1!=nfilas2) {
                printf("Operacion non valida para as matrices elexidas\n");
            }
            //producto desarrollado aquí porque las matrices son validas
            else if (operacion == '*' && ncolumnas1==nfilas2) {
                for (i = 1; i <= nfilas1; i++) { //selecciona fila de matriz 1
                    printf("\n");
                    for (j = 1; j <= ncolumnas2; j++) { //selecciona columnas de matriz 2
                        printf("\n");
                        prodmatriz[i][j] =0; // Inicializamos cada elemento del resultado a 0
                        for (k = 1; k <= ncolumnas1; k++) {
                            //interacciona cada elemento de la fila M1 con cada elemento de la columna M2
                            prodmatriz[i][j]+= matriz1[i][k] * matriz2[k][j];

                            //tan pronto interaccionen los tres elementos que hay en la fila M1 y columna M2, estos se sumarán y quedarán almacenados en prodmatriz
                        }

                    }
                }
                printf("Resultado da multiplicacion de matrices:\n");
                for (i = 1; i <= nfilas1; i++) {
                    for (j = 1; j <= ncolumnas2; j++) {
                        printf("%d ", prodmatriz[i][j]);  // Imprimimos cada elemento de la matriz resultante
                    }
                    printf("\n");  // Salto de línea para pasar a la siguiente fila y se parezca a una matriz
                }
            }
            else if (operacion == '+' && ncolumnas1!=ncolumnas2 && nfilas1!=nfilas2) {
                printf("Operacion non valida para as matrices elexidas\n");
            }
            //ojo con el operador lógico aquí porque tiene que expresarse bien detallada la intención
            else if (operacion == '+' && nfilas1==nfilas2 && ncolumnas1==ncolumnas2) {
                for (i = 1; i <= nfilas1; i++) {
                    printf("\n");
                    for (j = 1; j <= ncolumnas2; j++) {
                        summatriz[i][j]= matriz1[i][j] + matriz2[i][j];
                    }
                }
                printf("Resultado da suma de matrices:\n");
                for (i = 1; i <= nfilas1; i++) {
                    for (j = 1; j <= ncolumnas1; j++) {
                        printf("%d ", summatriz[i][j]);  // Imprimimos cada elemento de la matriz resultante
                    }
                    printf("\n");  // Salto de línea para pasar a la siguiente fila y se parezca a una matriz
                }
            }
        }
    }
    return 0;
}

// = un único igual é unha comparación
// == dous iguais son de asignación.


/*int main(int argc, char** argv) {

    int filas1, columnas1, filas2, columnas2, i, j, k;  // Declaramos las variables para las dimensiones de las matrices y contadores
    char operacion;  // Aquí guardaremos si el usuario quiere sumar ('s') o multiplicar ('m')

    // Paso 1: Pedimos al usuario el tamaño de la primera matriz (número de filas y columnas)
    printf("Introduce el número de filas y columnas de la primera matriz: ");
    scanf("%d %d", &filas1, &columnas1);  // Guardamos el número de filas y columnas de la primera matriz

    // Paso 2: Pedimos al usuario el tamaño de la segunda matriz
    printf("Introduce el número de filas y columnas de la segunda matriz: ");
    scanf("%d %d", &filas2, &columnas2);  // Guardamos el número de filas y columnas de la segunda matriz

    // Declaramos las matrices (tamaño máximo 3x3) y una matriz para el resultado
    int matriz1[3][3], matriz2[3][3], resultado[3][3];

    // Paso 3: Preguntamos al usuario qué operación quiere hacer: suma o multiplicación
    printf("Introduce la operación a realizar (s para suma, m para multiplicación): ");
    scanf(" %c", &operacion);  // Espacio antes de %c para que no lea el salto de línea anterior

    // Paso 4: Pedimos al usuario que introduzca los elementos de la primera matriz
    printf("Introduce los elementos de la primera matriz:\n");
    for (i = 0; i < filas1; i++) {  // Recorremos las filas
        for (j = 0; j < columnas1; j++) {  // Recorremos las columnas
            scanf("%d", &matriz1[i][j]);  // Guardamos cada elemento en la matriz1
        }
    }

    // Paso 5: Pedimos los elementos de la segunda matriz
    printf("Introduce los elementos de la segunda matriz:\n");
    for (i = 0; i < filas2; i++) {  // Recorremos las filas
        for (j = 0; j < columnas2; j++) {  // Recorremos las columnas
            scanf("%d", &matriz2[i][j]);  // Guardamos cada elemento en la matriz2
        }
    }

    // Paso 6: Realizamos la operación según la opción elegida por el usuario
    if (operacion == 's') {  // Si el usuario eligió suma
        if (filas1 == filas2 && columnas1 == columnas2) {  // Comprobamos que ambas matrices tengan el mismo tamaño
            // Sumamos las matrices
            for (i = 0; i < filas1; i++) {
                for (j = 0; j < columnas1; j++) {
                    resultado[i][j] = matriz1[i][j] + matriz2[i][j];  // Sumamos los elementos correspondientes
                }
            }
            // Mostramos el resultado de la suma
            printf("Resultado de la suma de matrices:\n");
            for (i = 0; i < filas1; i++) {
                for (j = 0; j < columnas1; j++) {
                    printf("%d ", resultado[i][j]);  // Imprimimos cada elemento de la matriz resultante
                }
                printf("\n");  // Salto de línea para pasar a la siguiente fila
            }
        } else {
            // Si las matrices no tienen el mismo tamaño, mostramos un mensaje de error
            printf("Error: las matrices deben tener el mismo tamaño para la suma.\n");
        }
    } else if (operacion == 'm') {  // Si el usuario eligió multiplicación
        if (columnas1 == filas2) {  // Comprobamos que el número de columnas de la primera matriz coincida con el número de filas de la segunda
            // Multiplicamos las matrices
            for (i = 0; i < filas1; i++) {
                for (j = 0; j < columnas2; j++) {
                    resultado[i][j] = 0;  // Inicializamos cada elemento del resultado a 0
                    for (k = 0; k < columnas1; k++) {
                        resultado[i][j] += matriz1[i][k] * matriz2[k][j];  // Realizamos la multiplicación y sumamos los productos
                    }
                }
            }
            // Mostramos el resultado de la multiplicación
            printf("Resultado de la multiplicación de matrices:\n");
            for (i = 0; i < filas1; i++) {
                for (j = 0; j < columnas2; j++) {
                    printf("%d ", resultado[i][j]);  // Imprimimos cada elemento de la matriz resultante
                }
                printf("\n");  // Salto de línea para pasar a la siguiente fila
            }
        } else {
            // Si las dimensiones no permiten multiplicar, mostramos un mensaje de error
            printf("Error: el número de columnas de la primera matriz debe ser igual al número de filas de la segunda.\n");
        }
    } else {
        // Si el usuario ingresó una operación no válida, mostramos un mensaje de error
        printf("Operación no válida.\n");
    }





    return (EXIT_SUCCESS);
}*/


