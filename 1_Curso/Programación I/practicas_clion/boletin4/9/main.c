#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char pais[4];
    int anos[11];
} Pais_Intervalo;

typedef struct {
    char codigoPais[4];
    int fechaInicial;
    int fechaFinal;
    char nombreParametro[10][32];
    double valorParametro[10][10];
} DatosEmpregos;

typedef struct {
    int dia,mes,ano;
} Date;

typedef struct{
    int año;
    double valores[10];
} ValoresAno;

typedef struct {
    ValoresAno valores;
    double mediana;
} Consultas;

double Mediana(double lista[], int tamaño) {
    double mediana;
    if (tamaño%2==1) {
        mediana = lista[tamaño/2];
    }
    else {
        mediana = (lista[tamaño/2]+lista[(tamaño/2)-1])/2;
    }
    return mediana;
}
//Esta función ordena una lista, necesita su tamaño
void Ordenar(double lista[], int tamaño) {
    int cambio = 0;
    for (int i = 0; i < (tamaño-1); i++){
        for (int j = 0; j < (tamaño-1); j++) {
            if (lista[j] > lista[j+1]) {
                double sube = lista[j];
                lista[j] = lista[j+1];
                lista[j+1] = sube;
                cambio = 1;
            }
        }
        if (cambio == 0) {
            break;
        }
    }
}
//Esta función extrae el código de pais, el año inicial y el final y los guarda con la estructura 'Pais_Intervalo'
Pais_Intervalo Leer_pais_intervalo(FILE *csv) {
    Pais_Intervalo todo;
    char cabeza[1024];
    if (fgets(cabeza, sizeof(cabeza), csv)!=NULL) {
        fgets(todo.pais, sizeof(todo.pais),csv);
        int i = 0;
        char *fin = NULL;
        char *principio = strchr(cabeza, '"');
        while ((strchr(principio,'"'))!=NULL) {
            principio+=4;
            fin = strchr(principio, '"');
            if (fin!=NULL) {
                todo.anos[i]=atoi(principio);

                principio = fin + 1;
            }
            i++;
        }
    }
    else {
        printf("Error leyendo la primera linea del archivo\n");
    }
    fclose(csv);
    return todo;
}
//Esta función genera un archivo de texto que almacena todas las lineas a partir de la primera sin '"' ni ',' y lo guarda en el archivo salida.txt//
void xera_txt(FILE *csv) {
    FILE* salida = fopen("salida.txt","w");
    if (salida!=NULL) {
        //Declaro 'linea' y le asigno la primera linea del archivo leído
        char linea[1024];
        fgets(linea,sizeof(linea),csv);
        //Mientras siga habiendo lineas con texto:
        while ((fgets(linea,sizeof(linea),csv))!=NULL) {
            //Recorro todos los caracteres de la lista
            for (char *p = linea; *p!='\0'; p++) {
                //Las ',' pasan a ser ' ' y las '"' se borran
                if (*p == ',') {
                    *p=' ';
                }
                if (*p == '"') {
                    memmove(p,p+1,strlen(p));
                    p--;
                }
            }
            //Si la linea está vacía salgo del bucle
            if ((linea[0]=='\0')||(linea[0]=='\n')||(linea[0]==' ')) {
                break;
            }
            //Reescribo la linea una vez limpia
            fprintf(salida,"%s",linea);
        }
        //Cierro el arhivo de salida y confirmo éxito
        fclose(salida);
        printf("Archivo 'salida.txt' generado exitosamente\n");
    }
    else {
        //Imprimo mensaje de error
        printf("Error al abrir el archivo salida.txt\n");
    }
    fclose(csv);
}
//Esta función guarda todos los datos anteriores en la estructura 'Datos_empregos' y lo traduce a binario en el archivo 'binario.dat'
DatosEmpregos Datos_asignar(FILE* csv,FILE* txt) {
    printf("Asignacion comenzada\n");
    //Declaro variables
    FILE* dat = fopen("binario.dat","wb");
    DatosEmpregos datos;
    Pais_Intervalo pais_intervalo = Leer_pais_intervalo(csv);
    //Asigno los 3 primeros elementos a los de la estructura 'Pais_Intervalo', ya que son los mismos
    datos.codigoPais[4] = pais_intervalo.pais;
    datos.fechaInicial = pais_intervalo.anos[1];
    datos.fechaFinal = pais_intervalo.anos[10];
    //Declaro la variable 'linea' que será la linea sobre la que trabajo en cada momento
    char linea[1024];
    //Creo un contador 'j' que lleva la cuenta de lineas que va avanzando y uno 'i' que itera los elementos
    int j = 0;
    //Mientras la linea no esta vacía:
    while ((fgets(linea, sizeof(linea), txt))!=NULL) {
        char *fin = NULL;
        char *principio = linea + 4;
        int i = 0;
        //Mientras haya otro ' ' después de principio:
        while (strchr(principio,' ')!=NULL) {
            //'fin' apunta al siguiente ' '
            fin = strchr(principio, ' ');
            if (i==0) {
                strncpy(datos.nombreParametro[i],principio,fin - principio);
            }
            if (i>1) {
                datos.valorParametro[j][i]=atof(principio);
            }
            //'principio' apunta al siguiente elemento a 'fin' y i aumenta en 1
            principio = fin + 1;
            i++;
        }
        j++;
    }
    fclose(csv);
    printf("Asignacion completada\n");
    printf("Convirtiendo a binario\n");
    fwrite(&datos,sizeof(DatosEmpregos),1,dat);
    if ((fwrite(&datos,sizeof(DatosEmpregos),1,dat))!=1) {
        printf("Error al traducir los archivos\n");
    }
    printf("Conversion completada\nArchivo 'binario.dat' generado exitosamente\n");
    fclose(dat);
    return datos;


}
//A esta función se le pasa un año y devuelve una estructura con los datos recogidos ese año
ValoresAno Consulta_por_data(FILE *dat, Date d) {
    DatosEmpregos datos;
    ValoresAno val_ano;
    fread(&datos,sizeof(DatosEmpregos),1,dat);
    int n = d.ano - datos.fechaInicial;
    printf("%d",n);
    for (int i = 0; i < 10;i++) {
        val_ano.valores[i] = datos.valorParametro[i][n];
    }
    val_ano.año = d.ano;
    fclose(dat);
    return val_ano;
}
//A esta función se le pasa un código de campo y pasa el valor de la mediana de esa seria
float Consulta_mediana_campo(FILE* dat, const char *campo) {
    double mediana = 0;
    DatosEmpregos datos;
    fread(&datos,sizeof(DatosEmpregos),1,dat);
    float valores[10];
    for (int i = 0; i < 10;i++){
        if (campo == datos.nombreParametro[i]) {
            for (int j = 0; j < 10; j++) {
                valores[j] = datos.valorParametro[i][j];
            }
        }
    }
    Ordenar(valores,10);
    mediana = Mediana(valores,10);
    fclose(dat);
    return mediana;
}

int main(void)
{
    Consultas consultas;
    Date fecha;
    FILE* AUT_jobs = fopen("AUT_jobs_2007_2016.csv", "r");
    if (AUT_jobs == NULL) {
        printf("Error al abrir el archivo");
        return 1;
    }
    Pais_Intervalo todo = Leer_pais_intervalo(AUT_jobs);
    printf("Pais: %s\n", todo.pais );
    printf("Inicio: %d\n", todo.anos[1]);

    for (int i = 2; i<10;i++) {
        printf("%d\n", todo.anos[i]);
    }

    printf("Fin: %d\n", todo.anos[10]);

    AUT_jobs = fopen("AUT_jobs_2007_2016.csv", "r");
    if (AUT_jobs == NULL) {
        printf("Error al abrir el archivo por segunda vez\n");
    }
    xera_txt(AUT_jobs);

    FILE* salida_txt = fopen("salida.txt", "r");
    AUT_jobs = fopen("AUT_jobs_2007_2016.csv", "r");
    if (salida_txt==NULL) {
        printf("Error al abrir el archivo 'salida.txt'\n");
    }
    if (AUT_jobs == NULL) {
        printf("Error al abrir el archivo por tercera vez\n");
    }
    DatosEmpregos datosEmpregos = Datos_asignar(AUT_jobs,salida_txt);
    FILE* binario_dat = fopen("binario.dat", "rb");

    printf("Seleccione la fecha a consultar(DD/MM/AAAA):\n");
    scanf("%d",&fecha.dia);
    scanf("%d",&fecha.mes);
    scanf("%d",&fecha.ano);
    consultas.valores = Consulta_por_data(binario_dat,fecha);
    printf("Los valores son:\n");
    for (int i = 0;i < 10; i++) {
        printf("%f\n",consultas.valores.valores[i]);
    }

    char campo[32];
    printf("Ahora seleccione un campo para obtener los valores:");
    for (int i = 0; i < 10; i++) {
        printf("%s\n",datosEmpregos.nombreParametro[i]);
    }
    scanf("%c", &campo);
    consultas.mediana = Consulta_mediana_campo(binario_dat,campo);
    printf("La mediana es: %f", consultas.mediana);
    fopen("binario.dat","br");

    return 0;
}
