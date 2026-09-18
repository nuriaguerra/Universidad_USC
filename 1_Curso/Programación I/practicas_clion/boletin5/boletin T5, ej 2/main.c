#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*Repetide o último exercicio do boletín anterior, pero agora considerando estes novos prototipos de funcións:
DatosEmpregos *Consulta_por_data(File* file, Date *d) //A esta función pásaselle unha data e devolve unha estrutura cos datos recollidos dese ano
float *Consulta_campo(File* file, char *campo) /*A esta función pásaselle o nome dun campo e devolve os valores de toda a serie*/


typedef  struct {
    char name_pais[4];
    char serie_pais[17];
    float *numero[10]; //numero de floats que hay en cada línea
    int D_inicio;
    int D_final;
}DatosEmpregos;
DatosEmpregos *vAustria; //creamos puntero global

int same_strings(char str1[], char str2[]) { //compara dos cadenas yendo caracter a caracter

    if(strlen(str1) != strlen(str2)) {
        return 1;
    }
    for(int i = 0; i < strlen(str1); i++) {
        if(str1[i] != str2[i]) {
            return 1;
        }
    }
    return 0;
}
void read_struct(FILE *dat) { //leemos todo el archivo y los datos los almacenamos en el struct
    if(dat == NULL) {
        printf("No se ha encontrado el archivo binario");
        exit(1);
    }
    vAustria = (DatosEmpregos *)malloc(sizeof(DatosEmpregos)*10);

    fread(vAustria, sizeof(*vAustria), 10, dat);

}


double calcular_mediana(FILE *dat, char serie_mediana[]) {

    if (dat == NULL) {
        printf("No se ha encontrado el archivo binario");
        exit(1);
    }
    read_struct(dat);
    double mediana;
    int NumDatos = vAustria[0].D_final-vAustria[0].D_inicio+1;
    for(int i = 0; i < 10; i++) {
        if(same_strings(serie_mediana, vAustria[i].serie_pais) == 0){
            if(NumDatos % 2 == 0) {
                char dato1[17];
                sprintf(dato1, "%.13lf", vAustria[i].numero[NumDatos / 2]);
                double float1 = atof(dato1);
                char dato2[17];
                sprintf(dato2, "%.13lf", vAustria[i].numero[(NumDatos / 2) - 1]);
                double float2 = atof(dato2);
                //printf("%.13lf, %.13lf",float1, float2);
                mediana = (float1 + float2)/2;
                //printf("%.13lf", mediana);
                return mediana;
            }
            if(NumDatos % 2 == 1) {
                char dato1[17];
                sprintf(dato1, "%.13lf", vAustria[i].numero[(NumDatos / 2) - 1]);
                mediana = atof(dato1);
                return mediana;
            }
        }
    }
    printf("\nValor de serie non disponible");
    exit(1);
}

typedef struct {
    float *pvalores[10];
}Resultado;

Resultado datos_ano(FILE *dat, int ano) {
    Resultado resultado;
    if(dat == NULL) {
        printf("\nError de apertura del archivo");
        exit(1);
    }
    read_struct(dat);
    if(vAustria[0].D_inicio<=ano && ano<=vAustria[0].D_final) {


        for (int k=0; k<10; k++) { //guardamos en la nueva struct el valor del año introducido por el usuario
            resultado.pvalores[k] = vAustria[k].numero[ano - vAustria[k].D_inicio];

            }
        }
    else {
        printf("\nAño no válido");
        exit(1);
    }
    return resultado;
}
// Obtener todos los valores de una serie y mostrarlos
void Consulta_campo(FILE *file, char *campo) { //esta es la nueva funcion que hay que incluir
    read_struct(file);//siempre que llamamos a una funcion hay que llamar a la funcion que nos lee los datos del .Dat. Si hubiesemos incluido el read_struct en los case del main nos hubiera liado más mandarle los argumentos a la funcion pero no tendríamos que llamar en cada función

    for (int i = 0; i < 10; i++) { //hacemos bucle sabiendo que hay 10 serie codes
        if (same_strings(vAustria[i].serie_pais, campo)) { //si coincide el serie code de la iésima struct con la que puso el usuario,
            int numDatos = vAustria[i].D_final - vAustria[i].D_inicio + 1; //habra 10 floats pero los calculamos por quedar de putos amos

            printf("\nLos valores de la serie %s son:\n", campo);
            for (int j = 0; j < numDatos; j++) {
                printf("%.2f ", vAustria[i].numero[j]); //si es la struct adecuada, imprimimos todos y cada uno de los elementos acumulados en el campo de valores, es decir, los floats
            }
            printf("\n");
            return;
        }
    }

    // Si no se encuentra la serie
    printf("Serie no encontrada.\n");
    exit(1);
}

int main() {
    FILE *dat = fopen("AUT_jobs_2007_2016.dat", "rb");
    if (dat == NULL) {
        printf("Error al abrir el archivo.\n");
        return 1;
    }

    int modo;
    printf("Pulse (1) para acceder a los datos guardados en un año concreto (2007-2016)\n");
    printf("Pulse (2) para consultar la mediana de un campo concreto\n");
    printf("Pulse (3) para acceder a los datos de una serie\n");
    printf("-> ");
    scanf("%d", &modo);

    switch (modo) {
        case 1: {
            int ano;
            printf("\nIntroduzca el año a consultar: ");
            scanf("%d", &ano);

            Resultado datos = datos_ano(dat, ano);

            printf("\nLos valores obtenidos son: ");
            for (int i = 0; i < 10; i++) {
                printf("\n%.2f", datos.pvalores[i]);
            }

            free(datos.pvalores);
            break;
        }
        case 2: {
            char serie_code[17];
            printf("\nIntroduzca el código de serie correspondiente: ");
            scanf("%s", serie_code);

            double mediana = calcular_mediana(dat, serie_code);
            printf("\nEl valor de la mediana es: %.2f\n", mediana);

            break;
        }
        case 3: {
            char serie_code[17];
            printf("\nIntroduzca el código de serie correspondiente: ");
            scanf("%s", serie_code);

            Consulta_campo(dat, serie_code);
            break;
        }
        default:
            printf("Opción no válida\n");
    }

    // Liberar memoria
    for (int i = 0; i < 10; i++) {
        free(vAustria[i].numero);
    }
    free(vAustria);

    fclose(dat);
    return 0;
}


/*
// Estructura para almacenar los datos de una serie de trabajo (con códigos y valores de series)
typedef struct {
    char cod[22];  // Código de la serie (hasta 21 caracteres + '\0')
    float a[10];   // Array de 10 valores (columnas para cada año)
} Serie;

// Estructura para almacenar los datos de un país con sus series de trabajo
typedef struct {
    char pais[22];  // Nombre del país (hasta 21 caracteres + '\0')
    Serie s[10];    // Array de 10 series de trabajo (una por cada año)
} DatosEmpregos;

// Estructura para almacenar una fecha (solo el año)
typedef struct {
    int year;  // Año (por ejemplo, 2007)
} Date;

// Función para consultar los datos de un país según una fecha específica
DatosEmpregos *Consulta_por_data(FILE *file, Date *d) {
    static DatosEmpregos m;  // Variable estática para almacenar los datos leídos

    // Leer los datos del archivo binario
    while (fread(&m, sizeof(m), 1, file) == 1) {  // Leer mientras haya datos
        // Verificar si el año coincide con el solicitado
        if (d->year >= 2007 && d->year <= 2016) {
            return &m;  // Retorna la estructura con los datos del país y su serie para el año solicitado
        }
    }
    return NULL;  // Si no se encuentra el año solicitado, devolver NULL
}

// Función para consultar los valores de una serie por código de campo
float *Consulta_campo(FILE *file, char *campo) {
    static float valores[10];  // Array estático para almacenar los valores de la serie

    DatosEmpregos m;  // Variable para almacenar los datos leídos

    // Leer los datos del archivo binario
    while (fread(&m, sizeof(m), 1, file) == 1) {  // Leer mientras haya datos
        // Buscar el código en las series de trabajo
        for (int i = 0; i < 10; i++) {
            // Comparar el código de la serie con el código dado
            if (strcmp(m.s[i].cod, campo) == 0) {
                // Copiar los valores de la serie al array temporal
                memcpy(valores, m.s[i].a, sizeof(valores));
                return valores;  // Retorna el array con los valores de la serie
            }
        }
    }

    return NULL;  // Si no se encuentra el código, devolver NULL
}

// Función principal para procesar el archivo CSV y generar el archivo binario
void ex8(FILE *csv) {
    // Abrir el archivo binario para escribir los datos
    FILE *bin = fopen("arquivo_binario.dat", "wb+");
    if (!bin) {
        perror("Error al abrir el archivo binario");
        return;  // Sale si no se puede abrir el archivo binario
    }

    DatosEmpregos p;  // Variable para almacenar los datos que se leerán del CSV

    // Leer los datos del archivo CSV
    for (int i = 0; i < 10; i++) {
        // Leer una línea del archivo CSV y almacenar los datos en la estructura p
        if (fscanf(csv,
                   "%21[^,],\"%21[^\"]\",\"%f\",\"%f\",\"%f\",\"%f\",\"%f\",\"%f\",\"%f\",\"%f\",\"%f\",\"%f\"",
                   p.pais, p.s[i].cod, &p.s[i].a[0], &p.s[i].a[1], &p.s[i].a[2],
                   &p.s[i].a[3], &p.s[i].a[4], &p.s[i].a[5], &p.s[i].a[6],
                   &p.s[i].a[7], &p.s[i].a[8], &p.s[i].a[9]) != 12) {
            printf("Error al leer la linea %d del CSV.\n", i + 1);
            fclose(bin);  // Cerrar archivo binario en caso de error
            return;
        }
    }

    // Escribir los datos leídos en el archivo binario
    fwrite(&p, sizeof(p), 1, bin);
    rewind(bin);  // Reposicionar el puntero al principio del archivo binario

    // Menú de selección de consulta
    int opcion;
    do {
        // Mostrar las opciones al usuario
        printf("Selecciona el tipo de consulta:\n");
        printf("1. Consulta por fecha\n");
        printf("2. Consulta valores de una serie\n");
        printf("3. Salir\n");
        printf("Opcion: ");
        if (scanf("%d", &opcion) != 1 || opcion < 1 || opcion > 3) {
            printf("Opcion no valida.\n");
            fclose(bin);  // Cerrar archivo binario en caso de entrada inválida
            return;
        }

        // Opción 1: Consultar por fecha
        if (opcion == 1) {
            Date d;
            printf("Dame una fecha (ano entre 2007 y 2016): ");
            if (scanf("%d", &d.year) != 1 || d.year < 2007 || d.year > 2016) {
                printf("Ano no valido.\n");
                continue;
            }
            rewind(bin);  // Volver al principio del archivo binario
            DatosEmpregos *data = Consulta_por_data(bin, &d);  // Realizar la consulta por fecha
            if (data) {
                // Mostrar los datos del país y la serie para el año solicitado
                for (int i = 0; i < 10; i++) {
                    printf("Codigo %s: %f\n", data->s[i].cod, data->s[i].a[d.year - 2007]);
                }
            } else {
                printf("No se encontraron datos para el ano %d.\n", d.year);
            }
        }
        // Opción 2: Consultar los valores de una serie
        else if (opcion == 2) {
            char cod[22];
            printf("Dame un codigo para obtener los valores de la serie: ");
            scanf("%21s", cod);  // Leer el código ingresado
            rewind(bin);  // Volver al principio del archivo binario
            float *valores = Consulta_campo(bin, cod);  // Consultar los valores
            if (valores) {
                // Mostrar los valores de la serie
                printf("Valores de la serie %s:\n", cod);
                for (int i = 0; i < 10; i++) {
                    printf("Ano %d: %f\n", 2007 + i, valores[i]);
                }
            } else {
                printf("Campo no encontrado: %s\n", cod);
            }
        }
    } while (opcion != 3);  // Continuar hasta que el usuario elija salir

    fclose(bin);  // Cerrar el archivo binario
}

int main(void) {
    // Abrir el archivo CSV para lectura
    FILE *csv = fopen("AUT_jobs_2007_2016.csv", "r");
    if (!csv) {
        perror("Error al abrir el archivo CSV");
        return EXIT_FAILURE;  // Salir si no se puede abrir el archivo CSV
    }

    char buffer[333];  // Variable para almacenar el encabezado del archivo CSV
    fgets(buffer, sizeof(buffer), csv);  // Leer el encabezado (no se usa)
    ex8(csv);  // Llamar a la función que procesa el CSV y realiza las consultas

    fclose(csv);  // Cerrar el archivo CSV
    return EXIT_SUCCESS;  // Finalizar el programa exitosamente
}
*/
/*memcpy es como un "copiar y pegar" en la memoria, pero más rápido.
Es útil cuando necesitas mover datos de un lugar a otro, como cuando estás trabajando con arreglos o estructuras de datos.
Recuerda que memcpy solo funciona si no hay áreas de memoria que se "superpongan" (si la memoria de origen y destino no se mezclan).
Si las áreas de memoria se superponen, debes usar otra función llamada memmove.

memcpy(destino, origen, cantidad_de_datos);
*/