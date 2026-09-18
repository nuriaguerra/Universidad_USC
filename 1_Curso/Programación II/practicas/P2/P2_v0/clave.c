#include <stdlib.h>  // Para malloc, free
#include <stddef.h>  // Para que non amose erro cando empregamos NULL
#include <stdio.h>   // Para printf
#include <string.h>  // Para strlen

#define C_MAX 50

typedef char TELEMENTO; /* tipo de datos de los elementos de la contraseña */
/* implementación, ahora ya no es opaca pues estamos en el .c de la librería, del tipo clave */
typedef struct {
    TELEMENTO *datos; /*caracteres de la contraseña*/
    unsigned short tam; /*tamaño de la clave*/
    unsigned short cifrado; /*numero para el cifrado*/
}STCLAVE; /*definición del tipo de datos estructura*/

typedef STCLAVE *clave; /*puntero a estructura*/
/* para crear una clave se proporciona un puntero a la dirección de memoria donde el TAD almacenará la clave, la función crear del TAD
asignará memoria, y guardará encapsuladamente la longitud y número de cifrado de la clave */
void crear(clave *c, unsigned short longitud, unsigned short cifrado)
{
    unsigned short i;

    /* crea espacio para el struct */
    *c = (clave) malloc(sizeof(STCLAVE));

    /* dentro del struct creamos el bloque dinámico para almacenar los caracteres de la clave */
    (*c)->datos = (TELEMENTO *) malloc(longitud*sizeof(TELEMENTO));

    /* guardamos el tamaño y número de cifrado como datos encapsulados en el struct del TAD */
    (*c)->tam = longitud;
    (*c)->cifrado = cifrado;
    /* inicializamos la contraseña a letras a */
    for (i=0; i<longitud; i++)
        *((*c)->datos + i) = 'a';
}

/* para introducir individualmente cada posición de la clave */
void asignar(clave *c, unsigned short posicion, TELEMENTO valor)
{
/* en lugar de asignar el valor que nos dan representamos el carácter
ASCII correspondiente a ese carácter ASCII desplazado el offset que
corresponda según su posición en la clave y el número de cifrado*/
    *((*c)->datos + posicion) = valor + posicion*(*c)->cifrado;
}

/* Función para liberar a memoria da clave */
/* Tendo en conta que a liberacion só se pode realizar se se crea previamente unha clave*/
void liberar(clave *c) {
    if (*c != NULL) {
        if ((*c)->datos != NULL) {
            free((*c)->datos);  /* libérase primero a memoria dos caracteres da clave creada */
            (*c)->datos = NULL;  /* establécese o punteiro a NULL */
        }
        free(*c);  /* libérase a memoria do struct */
        *c = NULL;  /* establécese o punteiro a NULL */
        printf("La clave fue liberada con éxito.\n");
    }
}

/* Recuperar un elemento da clave, aplicando o cifrado inverso */
TELEMENTO recuperar(clave c, unsigned short posicion) {
    TELEMENTO recuperado;

    // Debemos comprobar que a clave non sexa NULL
    // Comprobamos, ademáis, que a posición estea dentro do rango
    if (c == NULL || posicion >= c->tam) {
        printf("Posición inválida o clave no creada.\n");
        return 0;
    }

    // Recuperamos o valor orixinal da clave na posición dada
    recuperado = *((c)->datos + posicion) - posicion * (c)->cifrado;  // cifrado inverso, debemos despexar 'valor' na ecuación de cifrado
    // *((c)->datos + posicion) usamos * para dereferenciar o punteiro, isto proporciona o valor almacenado en datos[posicion]
    return recuperado;
}
/*Funcion para obter a lonxitude da clave*/
unsigned short lonxitude(clave c) {
    return c ? c->tam : 0;
}

/*Funcion para imprimir a clave por pantalla*/
void imprimir(clave c, int modo) {
    if (c == NULL) {
        printf("No hay ninguna clave creada.\n");
        return; //non se pon return 0 por tratarse dun void
    }
    for (unsigned short i = 0; i < c->tam; i++) {
        if (modo == 0) { //Cando o modo é 0 o programa debe escribir os caracteres coma normalmente
            printf("%c", recuperar(c, i));
        } else if (modo == 1) { // Cando o modo é 1 o programa debe subtituir os caracteres por asteríscos
            printf("*");
        } else if (modo == 2){ //cando o modo é 2 o programa debe subtituir só algúns caracteres por asteriscos, aleatoriamente
            printf("%c", (rand() % 2) ? '*' : recuperar(c, i)); //rand() % 2 xera un número aleatorio, 0 ou 1, se é 1 devolve un * e en caso contrario amosa o caracter
        }
    }
}
/*Funcion para convertir unha cadea nunha clave*/
void cadena2clave(clave *c, const char *cadena, unsigned short cifrado) { 
//const char *nombre refírese a un punteiro a unha cadea de caracteres inmutable.
//Isto significa que se pode cambiar a direción a que apunta o punteiro, pero non se pode modificar o contido da cadea á que apunta.
    unsigned short tam = strlen(cadena); //Úsase strlen para calcular a lonxitude dunha cadea de caracteres
    crear(c, tam, cifrado);
    for (unsigned short i = 0; i < tam; i++) {
        asignar(c, i, cadena[i]);
    }
}
/*Funcion para comprobar se é correcta unha clave ingresada*/
int compruebaclave(clave c, int modo){
    if (c == NULL) {
        printf("No hay ninguna clave creada, por lo que no se puede comprobar.\n");
        return 0;
    }
    char entrada[c->tam + 1]; //c->tam é a lonxitude da clave orixinal (sen contar \0), polo que debemos sumar 1 para incluir o carácter \0 de final da cadea.
    //se non engadimos este +1 ao ingresar o usuario a cadea isto podería levar a desboradmento do bluffer ou a acesos inválidos de memoria
    if (modo == 0){ //O usuario debe ingrear a clave na súa totalidade
        printf("Ingrese o contrasinal completo: ");
        scanf("%s", entrada);
        if (strlen(entrada) != c->tam){
            printf("Tamaño incorrecto do contrasinal\n");
            return 0;
        }
        for (unsigned short i = 0; i < c->tam; i++) {
            if (entrada[i] != recuperar(c, i)) {
                return 0;
            }
        }
        return 1;
    } else if (modo == 1) { // O usuario unicamente debe ingresar uns determinados caracteres 
        char ocultos[c->tam +1];
        int indices_ocultos[c->tam];
        unsigned short numeros_ocultos = 0;

        printf("Clave dada: ");
        for (unsigned short i = 0; i < c->tam; i++) {
            if (rand() % 2 == 1) {
                printf("*"); // Ocultamos algúns caracteres
                ocultos[i] = '*'; //márcanse os caracteres que o usuario debe ingresar 
                indices_ocultos[numeros_ocultos++] = i; //Almacénanse a posición de cada * en indices_ocultos[]
            } else {
                ocultos[i] = recuperar(c, i);
                printf("%c", ocultos[i]);
            }
        }
        ocultos[c->tam] ='\0'; //engade o carácter nulo ('\0') ao final do array ocultos
        printf("\nIngrese los %hu caracteres faltantes en orden: ", numeros_ocultos);
        scanf("%s", entrada);

        if (strlen(entrada) != numeros_ocultos) { //verifícase que o número introducido coincida co número de números ocultos
            printf("Error: la cantidad de caracteres ingresados no coincide con los ocultos.\n");
            return 0;
        }
        
        for (unsigned short j = 0; j < numeros_ocultos; j++) {
            if (entrada[j] != recuperar(c, indices_ocultos[j])) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

void clave2cadea (clave c, char *cadena) { //non podemos poñer const char *cadena porque queremos modificar a cadea
    if (c == NULL) { // Comprobamos que a clave non sexa NULL
        printf("Non hai ningunha clave creada.\n");
        return;
    }
    for (unsigned short i = 0; i < c->tam; i++) { // Recorremos a clave
        // Engadimos cada carácter á cadea recuperando o carácter orixinal aplicando o cifrado inverso
        cadena[i] = recuperar(c, i); // Recuperamos cada carácter da clave
    }
    cadena[c->tam] = '\0'; // Engadimos o carácter nulo ao final da cadea
}