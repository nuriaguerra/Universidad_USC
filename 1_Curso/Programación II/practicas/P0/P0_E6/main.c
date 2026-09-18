/*
 * PROGRAMA PARA REALIZAR OPERACIONES BÁSICAS CON UNA MATRIZ DINÁMICA
 *
 * OBJETIVO: DEPURAR USANDO LAS HERRAMIENTAS DE NETBEANS. EL PROGRAMA TIENE COMO MÍNIMO SEIS ERRORES
 * DOCUMENTAR LAS CORRECCIONES INTRODUCIDAS, PONIENDO UN COMENTARIO CON LA SENTENCIA INCORRECTA AL
 * LADO DE LA SENTENCIA CORREGIDA
 *
 * PRUEBAS:
 * - número de filas o columnas: 0
 * - acceder a un dato con índices negativos
 * - verificar todas las operaciones, para matrices pequeñas (2,3 filas/cols)
 *      - número de filas y columnas distintos en las dos matrices
 *      - número de filas igual y de columnas distinto
 *      - número de columnas igual y de filas distinto
 * 
 * ¿Se está liberando correctamente la memoria en todos los casos? Una vez modificada la liberación de
    memoria, prueba a crear las matrices, destruirlas y salir del programa (opción '0'). ¿Está finalizando la
    ejecución de forma correcta?

    Non, é necesario eliminar a duplicación de destruirMatriz(aux) no case "6" ademais que debemos engadir destruirMatriz(a) e destruirMatriz(b) 
    para case "0" dado que non liberamos a memoria asignadas as matrices a e b, e para que non se porduza un segmentation fault deberemos engadir
    no case "7" que os punteiros pasen a apuntar a NULL. Deste xeito o programa está finalizando de forma correcta e libera memoria de forma correctamente.
 */

#include <stdio.h> //é necesario engadir esta librería para empregar scanf e printf
#include "matriz.h"

int main(int argc, char** argv) { //para evitar advertencias no programa poderíamos eliminar argc e argv xa que non se empregan, pero non é necesario
    int f, c; //eliminamos a declaración de i e k xa que nunca as empregamos no código, int i, k, f, c
    float valor;
    matriz *a = 0, *b = 0, *aux = 0;
    char opcion, resp;


    do {
        printf("---------------------Libreria matrices---------------------\n\n");
        printf("1-Crear matrices\n");
        printf("2-Asignar elementos\n");
        printf("3-Obtener elemento\n");
        printf("4-Imprimir matrices\n");
        printf("5-Sumar matrices\n");
        printf("6-Producto de matrices\n");
        printf("7-Eliminar matrices\n");
        printf("0-Salir\n");
        printf("Opcion: ");
        scanf(" %c", &opcion);


        switch (opcion) {
            case '0':
                destruirMatriz(a); //engadimos entas dúas destrucións porque senon non estariamos liberando correctamente a memoria no caso de non realizar o paso 7 con anterioridade
                destruirMatriz(b);
                printf("Saliendo del programa\n");
                break;
            case '1':
                printf("Introduzca el numero de filas de la matriz 'a': ");
                scanf("%d", &f); //cambiamos %f por %d xa que temos definido f coma un enteiro
                printf("Introduzca el numero de columnas de la matriz 'a': ");
                scanf("%d", &c);
                if (c <= 0 || f <= 0){
                    printf("A matriz non se puido xerar, numero de filas ou columnas inválido\n"); //engadimos o if en caso de que se introduzan valores incorrectos
                    break;
                }else
                    a = crearMatriz(f, c);

                printf("Introduzca el numero de filas de la matriz 'b': ");
                scanf("%d", &f); //cambiamos %f por %d xa que temos definido f coma un enteiro
                printf("Introduzca el numero de columnas de la matriz 'b': ");
                scanf("%d", &c);
                if (c <= 0 || f <= 0){
                    printf("A matriz non se puido xerar, numero de filas ou columnas inválido\n"); //engadimos o if en caso de que se introduzan valores incorrectos
                    break;
                }else
                    b = crearMatriz(f, c);

                break;
            case '2':
                printf("Matriz A\n");
                for (f = 0; f < a->filas; f++)
                    for (c = 0; c < a->columnas; c++) {
                        printf("Introduzca el valor de la posicion %dx%d: ", f + 1, c + 1);
                        scanf("%f", &valor);
                        asignarElemento(f, c, valor, a);
                    }
                printf("Matriz B\n");
                for (f = 0; f < b->filas; f++)
                    for (c = 0; c < b->columnas; c++) {
                        printf("Introduzca el valor de la posicion %dx%d: ", f + 1, c + 1);
                        scanf("%f", &valor);
                        asignarElemento(f, c, valor, b); //debemos cambiar asignarElemento(f, c, valor, a) por asignarElemento(f, c, valor, b), xa que estamos creando a matriz B
                    }

                break;
            case '3':
                do {
                    printf("De que matriz quieres ver un elemento? (a/b): ");
                    scanf(" %c", &resp);
                } while (resp != 'a' && resp != 'b');
                printf("Introduce fila y columna (fila columna): "); //Hai que ter en conta que a numeración parte de 0 ao pedir o número
                scanf("%d %d", &f, &c);
                
                if (c <= 0 || f <= 0){ //Introducimos o if en caso de que se queira aceder a un número con índices negativos
                    printf("Índice introducido non válido\n");
                    break;
                }
                else{
                    if (resp == 'a') {
                        valor = obtenerElemento(f, c, a); //debemos cambiar obtenerElemento(f, c, b) por obtenerElemento(f, c, a) xa que estamos mirando a matriz A 
                        printf("El valor de la fila y columna seleccionada es: %f\n", valor);
                    } else if (resp == 'b') {
                        valor = obtenerElemento(f, c, b); //debemos cambiar obtenerElemento(f, c, a) por obtenerElemento(f, c, b) xa que estamos mirando a matriz B
                        printf("El valor de la fila y columna seleccionada es: %f\n", valor);
                    }
                    break;
                }
                
            case '4':
                printf("Matriz A\n");
                imprimirMatriz(a);
                printf("Matriz B\n");
                imprimirMatriz(b);
                break;
            case '5':
                aux = suma(a, b);
                imprimirMatriz(aux);
                destruirMatriz(aux);
                break;
            case '6':
                aux = producto(a, b);
                imprimirMatriz(aux);
                destruirMatriz(aux);
                //É innecesaro destruir dúas veces a matriz, polo tanto sobra destruirMatriz(aux);
                break;
            case '7':
                destruirMatriz(a);
                a =NULL; //Para que o punteiro apunte a NULL
                destruirMatriz(b);
                b =NULL; //Para que o punteiro apunte a NULL
                printf("Matrices eliminadas...\n");
                break;
            default:
                printf("Opcion incorrecta\n");
                break;
            
        }
    } while (opcion != '0');
    
    return (EXIT_SUCCESS);
}