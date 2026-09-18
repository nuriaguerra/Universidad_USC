#include <stdio.h>
#include <string.h>
#include <stdlib.h>
typedef struct {
    char pais[4];
    int inicio;
    int fin;
} Pais_Intervalo;

Pais_Intervalo Leer_pais_intervalo(FILE *csv) {
    Pais_Intervalo todo;
    char cabeza[1024];

    if (fgets(cabeza, sizeof(cabeza), csv)!=NULL) {

        fgets(todo.pais, sizeof(todo.pais),csv);
        int contador = 0;
        char *fin = NULL;
        char *principio = strchr(cabeza, '"');
        while ((fin = strchr(principio,'"'))!=NULL) {
            principio+=4;
            fin = strchr(principio, '"');

            if (fin!=NULL) {

                int largo = fin - principio;
                if (contador==1) {
                    todo.inicio = atoi(principio);
                }
                else {
                    todo.fin = atoi(principio);
                }
                contador ++;
                principio = fin + 1;

            }
        }
    }
    else {
        printf("Error leyendo la primera linea del archivo\n");
    }
    return todo;
}


int main(void) {
    FILE* entrada = fopen("C:/Users/lucas/CLionProjects/tema4/boletin4/6/AUT_jobs_2007_2016.csv", "r");
    if (entrada == NULL) {
        printf("Error ao abrir o arquivo");
        return 1;
    }
    Pais_Intervalo todo = Leer_pais_intervalo(entrada);
    printf("Pais: %s\n", todo.pais );
    printf("Ano de inicio: %d\n", todo.inicio);
    printf("Ano de fin: %d\n", todo.fin);

    fclose(entrada);
    return 0;
}
