#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
        while ((strchr(principio,'"'))!=NULL) {
            principio+=4;
            fin = strchr(principio, '"');

            if (fin!=NULL) {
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
    fclose(csv);
    return todo;
}


void xera_txt(FILE *csv) {
    FILE* salida = fopen("salida.txt","w");
    if (salida!=NULL) {
        char linea[1024];
        fgets(linea,sizeof(linea),csv);
        while ((fgets(linea,sizeof(linea),csv))!=NULL) {
            for (char *p = linea; *p!='\0'; p++) {
                if (*p == ',') {
                    *p=' ';
                }
                if (*p == '"') {
                    memmove(p,p+1,strlen(p));
                    p--;
                }
            }
            fprintf(salida,"%s",linea);
            if ((linea[0]=='\0')||(linea[0]=='\n')||(linea[0]==' ')) {
                break;
            }
        }

        fclose(salida);
        printf("Archivo 'salida.txt' generado exitosamente\n");
    }
    else {
        printf("Error al abrir el archivo salida.txt\n");
    }
    fclose(csv);
}



int main(void)
{
    FILE* entrada = fopen("AUT_jobs_2007_2016.csv", "r");
    if (entrada == NULL) {
        printf("Error al abrir el archivo");
        return 1;
    }
    Pais_Intervalo todo = Leer_pais_intervalo(entrada);
    printf("Pais: %s\n", todo.pais );
    printf("Inicio: %d\n", todo.inicio);
    printf("Fin: %d\n", todo.fin);

    entrada = fopen("AUT_jobs_2007_2016.csv", "r");
    if (entrada == NULL) {
        printf("Error al abrir el archivo por segunda vez\n");
    }
    xera_txt(entrada);
    fclose(entrada);
    return 0;
}
