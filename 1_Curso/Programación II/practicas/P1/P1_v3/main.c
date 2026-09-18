#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "clave.h"

int main(int argc, char** argv) {
    
    srand(time(NULL)); //creamos unha semente para que rand xere números aleatorios de acordo co tempo 
    clave clave1 = NULL; //inciciamos a clave1 en NULL para que non ocurran erros
    unsigned short longitud, cifrado, posicion;
    TELEMENTO valor;
    char opcion;
    
    if (argc == 2){
        printf("Error en el número de argumentos introducidos.\n");
        return (EXIT_FAILURE);
    } else if (argc >= 3) {
        longitud = argc - 2; // O tamaño da clave é o número total de argumentos menos o nome do executable e o número de cifrado
        cifrado = (unsigned short) strtoul(argv[argc - 1], NULL, 10); // usamos unsigned short porque strtoul devolve un unsigned long
        // Deste xeito convertimos o último argumento a número

        crear(&clave1, longitud, cifrado);

        for (posicion = 0; posicion < longitud; posicion++) {
            valor = (TELEMENTO) argv[posicion + 1][0]; // Añadindo [0] extráese só o primeiro carácter de cada argumento
            asignar(&clave1, posicion, valor);
        }

        printf("Clave creada con %hu elementos y cifrado %hu.\n", longitud, cifrado);
    }
    
    do{
        printf("\n--------------------\n");
        printf("\na) Crea clave");
        printf("\nb) Liberar clave");
        printf("\nc) Recuperar posición clave");
        printf("\nd) Longitud clave");
        printf("\ne) Imprimir clave sin ocultar caracteres");
        printf("\nf) Imprimir clave ocultando todos los caracteres");
        printf("\ng) Imprimir clave ocultando algunos caracteres");
        printf("\nh) Creación clave a partir de cadena de texto");
        printf("\ni) Comprobar clave (completa)");
        printf("\nj) Comprobar clave (partes)");
        printf("\ns) Salir");
        printf("\n--------------------\n");
        printf("\nOpcion: ");
        scanf(" %c",&opcion);
        switch(opcion){
            case 'a':
                // Verificamos se xa hai unha clave creada, e se é o caso, liberar a memoria antes de crear unha nova
                liberar(&clave1);
                printf("Introduce el tamanho de la clave: ");
                scanf("%hu",&longitud);
                printf("Introduce el número para cifrar la clave: ");
                scanf("%hu",&cifrado);
                crear(&clave1,longitud,cifrado);
                //Asigno valores á clave a partir do que teclea o usuario
                
                for (posicion=0;posicion<longitud;posicion++)
                {
                    printf("Elemento %d de la clave: ",posicion);
                    scanf(" %c",&valor);
                    asignar(&clave1,posicion,valor);
                }
                break;
            case 'b':
                // Liberar a clave se foi creada
                if (clave1 != NULL)
                    liberar(&clave1);
                else
                    printf("No hay ninguna clave que se deba liberar.\n");
                break;
            case 'c':
                printf("Introduzca la posición del elemento que se quiera recuperar: ");
                scanf("%hu", &posicion);
                TELEMENTO valor_recuperado = recuperar(clave1, posicion);
                if (valor_recuperado != 0) {
                    printf("Elemento recuperado en la posición %hu: %c\n", posicion, valor_recuperado);
                }
                break;
            case 'd':
                printf("La longitud de la clave es %hu\n", lonxitude (clave1));
                break;
            case 'e':
                imprimir(clave1, 0);
                break;
            case 'f':
                imprimir(clave1, 1);
                break;
            case 'g':
                imprimir(clave1, 2);
                break;
            case 'h':
                // Verificamos, antes de crear unha nova clave, se existe unha clave creada, se é o caso, liberar a memoria antes de crear unha nova
                liberar(&clave1);
                char cadena[100];
                printf("Introduce la clave:");
                scanf("%s", cadena);
                printf("Introduce el número de cifrado:");
                scanf("%hu", &cifrado);
                cadena2clave(&clave1, cadena, cifrado);
                break;
            case 'i':
                if (compruebaclave(clave1, 0) == 1) 
                // Poderíase simplificar poñendo (compruebaclave(clave1, 0)) unicamente e non igualendo a 1, xa que calqueria valor distinto de 0 considérase verdadeiro.
                    printf("Clave correcta!\n");
                else
                    printf("Clave incorrecta!\n");
                break;
            case 'j':
                if (compruebaclave(clave1, 1) == 1)
                    printf("Clave correcta!\n");
                else
                    printf("Clave incorrecta!\n");
                break;
            case 's':
                liberar(&clave1); // liberamos antes de salir
                printf("Salimos del programa\n");
                break;
            default:
                printf("Opcion incorrecta\n");
        }
    }while (opcion!='s');
    liberar(&clave1); //para liberar a memoria correctamente unha vez rematado o programa
    return (EXIT_SUCCESS);
}