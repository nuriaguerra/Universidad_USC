#include <stdio.h>
#include <stdlib.h>
#include "clave.h"

int main(int argc, char** argv) {
    clave clave1;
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
        printf("\ns) Salir");
        printf("\n--------------------\n");
        printf("\nOpcion: ");
        scanf(" %c",&opcion);
        switch(opcion){
            case 'a':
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
            case 's':
                printf("Salimos del programa\n");
                break;
            default:
                printf("Opcion incorrecta\n");
        }
    }while (opcion!='s');
    return (EXIT_SUCCESS);
}
 

