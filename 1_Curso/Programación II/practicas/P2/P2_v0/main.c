#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> //Para getopt
#include <getopt.h>  //Para empregar 'optarg'
#include "usuario.h"
#include "solicitudes.h"

/*Función para o arquivo no que se van gardar os datos*/
char* obterFicheiro(int argc, char** argv) { //Devolve un punteiro a unha cadea de texto (o nome dun ficheiro).
    char *fichero = NULL; // Inicializamos o punteiro a NULL
    int o; // Procesamos argumentos con getopt
    while ((o = getopt(argc, argv, "f:")) != -1) { //getopt procesa os argumentos (-1 significa que non hai máis argumentos)
        if (o == 'f') { //Se se atopa a opción -f
            fichero = optarg; //contén a cadea co argumento da opción, neste caso o nome do ficheiro
        }
    }
    // Se non se proporciona o argumento -f, debemos abrir o arquivo por defecto
    if (!fichero) {
        fichero = "usuarios.csv";
    }
    printf("O archivo a usar é: %s\n", fichero);
    return fichero;
}

int main(int argc, char** argv) {
    char *fichero = obterFicheiro(argc, argv); //Chamamos á función para obter o nome do ficheiro

    TLISTA listaUsuarios; //Creamos unha lista de usuarios
    crearLista(&listaUsuarios);
    TCOLA colaEntradas; //Creamos a cola de entradas
    crearCola(&colaEntradas);

    lerUsuariosFicheiro(&listaUsuarios, fichero);


    //Creamos o menú principal
    char opcion;
    do{
        printf("\n---Menú inicial---\n");
        printf("\na) Dar de alta a usuario.");
        printf("\nb) Dar de baixa a usuario.");
        printf("\nc) Solicitar entradas para o evento.");
        printf("\nd) Ver número de solicitudes para o evento.");
        printf("\ne) Vender entradas para o evento.");
        printf("\nf) Sair.");
        printf("\n--------------------\n");
        printf("\nOpcion: ");
        scanf(" %c",&opcion);

        switch (opcion){
            case 'a':
                darAltaUsuario (&listaUsuarios);
                break;
            case 'b':
                darBaixaUsuario (&listaUsuarios);
                break;
            case 'c':
                recibirSolicitudes (&colaEntradas, listaUsuarios);
                break;
            case 'd':
                consultarSolicitudes (colaEntradas);
                break;
            case 'e':
                venderEntradas (&colaEntradas);
                break;
            case 'f':
                gardarUsuariosFicheiro (listaUsuarios, fichero); //Gardamos os cambios no ficheiro csv
                destruirLista(&listaUsuarios); //Eliminamos tanto a lista como a cola creada antes de sair
                destruirCola (&colaEntradas); //Destruimos a cola para liberar memoria
                printf("Saimos do programa.\n");
                break;
            default:
                printf("Opción inválida.\n");
        }
    } while (opcion != 'f');
    return (EXIT_SUCCESS);
}
