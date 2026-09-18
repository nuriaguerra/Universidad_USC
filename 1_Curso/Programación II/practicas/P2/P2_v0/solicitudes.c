#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "solicitudes.h"

/*Función para recibir as solcitudes das entradas*/
void recibirSolicitudes (TCOLA *q, TLISTA l){
    char email[E_MAX]; // Creamos un array para almacenar o correo dado polo usuario
    int seguirPreguntando = 1; // Variable de control para o bucle

    if (esListaVacia(l)) { // Comprobamos se a lista de usuarios está baleira, se o estivese non poderíamos recibir solicitudes
        printf("Non hai usuarios rexistrados polo que non se poden recibir solicitudes.\n");
        return;
    }

    while (seguirPreguntando==1) { //Mentres que a variable de control sexa 1, seguimos preguntando
        printf("Introduza un correo para a solicitude (0 para sair): ");
        scanf("%s", email);

        // Se o usuario introduce "0", saímos do bucle
        if (strcmp(email, "0") == 0) { //Para iso comparamos o email introducido co 0
            seguirPreguntando = 0; //Se é o caso, cambiamos a variable de control a 0
            printf("Saíndo do proceso de solicitude...\n");
        } else {
            
            TPOSICION p; // Creamos un punteiro para a lista
            Usuario u; // Creamos un usuario para almacenar os datos que imos recuperar da lista
            TIPOELEMENTOCOLA sol; // Creamos un elemento para a cola que gardará o email introducido

            p = primeroLista(l); // Comezamos a buscar o usuario polo principio da lista
            int atopado = 0; // Variable de control para saber se atopamos o usuario ou non

            while (p != finLista(l)) {
                recuperarElementoLista(l, p, &u); // Recuperamos os datos do usuario na posición p

                if (strcmp(u.email, email) == 0) { // Comparamos o email rexistrado co introducido polo usuario
                    atopado = 1; // Se atopamos o usuario, cambiamos a variable de control a 1

                    if (compruebaclave(u.contrasinal, 0)) { //Comprobamos que a clave é correcta

                        strcpy(sol.email, email);  // Copiamos o email introducido dentro da estrutura que creamos para a cola

                        anadirElementoCola(q, sol);  // Engadimos á cola a solicitude
                        printf("Solicitude foi engadida correctamente.\n");
                    } else {
                        printf("O contrasinal é incorrecto, probe novamente.\n");
                    }
                }

                p = siguienteLista(l, p); //En caso contrario seguimos buscando o usuario na lista
            }

            if (atopado == 0) // Se non logramos atopar o usuario na lista
                printf("O usuario con ese correo non está rexistrado.\n");
        }
    }
}

/*Función para consultar o numero total de solicitudes feitas*/
void consultarSolicitudes(TCOLA q) {
    if (esColaVacia(q) == 1) { // Comprobamos se a cola está baleira, polo que non poderiamos consultar nada
        printf("Non hai solicitudes que se poidan consultar\n");
        return;
    }

    TCOLA temporal; // Creamos unha cola temporal para non perder os datos da cola orixinal
    crearCola(&temporal);
    TIPOELEMENTOCOLA correo; //Creamos un correo para almacenar os datos que imos consultar
    int num = 0; //Iniciamos o contador de solicitudes en 0

    // Pasamos todos os elementos á cola temporal
    while (esColaVacia(q) == 0) {
        consultarPrimerElementoCola(q, &correo); // Consultamos o primeiro elemento da cola orixinal
        anadirElementoCola(&temporal, correo); // Gardamos en temporal o correo atopado na cola
        suprimirElementoCola(&q); // Eliminamos o elemento da cola orixinal
        num++; // Incrementamos o contador de solicitudes
    }

    
    while (esColaVacia(temporal) == 0) { // Volvemos copiar os datos á cola orixinal partindo do recollido na cola temporal
        consultarPrimerElementoCola(temporal, &correo); // Consultamos o primeiro elemento da cola temporal
        anadirElementoCola(&q, correo); // Gardamos na cola orixinal o correo atopado na cola temporal
        suprimirElementoCola(&temporal); //eliminamos o elemento da cola temporal
    }

    destruirCola(&temporal); // Eliminamos a cola temporal definitivamente

    printf("O número de solicitudes é: %d\n", num);
}

/*Función para a venta de entradas aos respectivos solicitantes*/
void venderEntradas(TCOLA *q) {
    int num; // Variable para almacenar o número de entradas que se van vender
    TIPOELEMENTOCOLA correo; //Creamos un correo para almacenar os datos que imos vender

    if (esColaVacia(*q) == 1) { // Comprobamos se a cola está baleira, se o estivese non poderíamos vender entradas
        printf("Non hai solicitudes que se poidan vender\n");
        return;
    }

    printf("Introduza o número de entradas que se van vender: ");
    scanf("%d", &num);

    for (int i = 0; i < num && esColaVacia(*q) ==0; i++) { //Realizamos o bucle mentres que a cola non estea baleira e que o numero sexa menor que o numero que quere o comprador, porque empézase en 0
        consultarPrimerElementoCola(*q, &correo); //Vanse vendendo entradas por orde de chegada
        printf("A entrada %d vendeuse a: %s\n", i, correo.email);
        suprimirElementoCola(q); // Eliminamos da cola o correo ao que se vendeu
    }

    if (esColaVacia(*q) == 1) {
        printf("Xa non quedan máis solicitudes na cola.\n");
    }
}
