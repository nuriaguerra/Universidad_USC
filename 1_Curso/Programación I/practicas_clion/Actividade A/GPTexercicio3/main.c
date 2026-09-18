#include <stdio.h>

#define MAX_ESTUDIANTES 100  // Definimos el número máximo de estudiantes
#define MAX_NOMBRE 100      // Definimos el tamaño máximo para el nombre del estudiante
#define MAX_CALIFICACIONES 3 // Definimos el número de calificaciones que tendrá cada estudiante

// Definición de la estructura Estudiante
typedef struct {
    int id;                  // ID único para cada estudiante
    char nombre[MAX_NOMBRE]; // Nombre del estudiante
    int edad;                // Edad del estudiante
    float calificaciones[MAX_CALIFICACIONES]; // Calificaciones del estudiante (máximo 3)
} Estudiante;

// Función para leer los datos de un archivo CSV y guardarlos en un archivo binario
void leerYGuardarBinario(const char* archivoCSV, const char* archivoBinario) {
    // Abrir archivo CSV para lectura
    FILE *csv = fopen(archivoCSV, "r");
    // Abrir archivo binario para escritura
    FILE *bin = fopen(archivoBinario, "wb");

    // Comprobamos si los archivos se abrieron correctamente
    if (!csv || !bin) {
        printf("Error al abrir los archivos.\n");
        return; // Si hay un error al abrir los archivos, salimos de la función
    }

    // Declaramos un arreglo de estudiantes y un contador
    Estudiante estudiantes[MAX_ESTUDIANTES];
    int contador = 0;

    // Leemos y descartamos la primera línea que es el encabezado del CSV
    char encabezado[200];
    fgets(encabezado, sizeof(encabezado), csv);

    // Leemos los datos de los estudiantes y los guardamos en el archivo binario
    while (fscanf(csv, "%d,%99[^,],%d,%f,%f,%f\n",
                  &estudiantes[contador].id,
                  estudiantes[contador].nombre,
                  &estudiantes[contador].edad,
                  &estudiantes[contador].calificaciones[0],
                  &estudiantes[contador].calificaciones[1],
                  &estudiantes[contador].calificaciones[2]) != EOF) {
        if (contador >= MAX_ESTUDIANTES) break; // Evitar desbordar el arreglo de estudiantes
        // Escribimos cada estudiante en el archivo binario
        fwrite(&estudiantes[contador], sizeof(Estudiante), 1, bin);
        contador++;
    }

    // Cerramos ambos archivos
    fclose(csv);
    fclose(bin);
}

// Función para imprimir los datos de un estudiante
void imprimirEstudiante(const Estudiante* estudiante) {
    // Imprime los detalles del estudiante
    printf("ID: %d, Nombre: %s, Edad: %d, Calificaciones: %.2f, %.2f, %.2f\n",
           estudiante->id, estudiante->nombre, estudiante->edad,
           estudiante->calificaciones[0], estudiante->calificaciones[1], estudiante->calificaciones[2]);
}

// Función para consultar un estudiante por su ID
void consultarEstudiantePorID(FILE* bin, int idBuscar) {
    Estudiante estudiante;
    int encontrado = 0; // Bandera para verificar si encontramos al estudiante

    // Nos aseguramos de leer desde el inicio del archivo binario
    fseek(bin, 0, SEEK_SET);

    // Leemos el archivo binario estudiante por estudiante
    while (fread(&estudiante, sizeof(Estudiante), 1, bin)) {
        if (estudiante.id == idBuscar) {  // Si el ID coincide, imprimimos los datos del estudiante
            imprimirEstudiante(&estudiante);
            encontrado = 1;
            break;  // Si encontramos al estudiante, no es necesario seguir buscando
        }
    }

    if (!encontrado) {  // Si no encontramos el estudiante con ese ID
        printf("Estudiante no encontrado.\n");
    }
}

// Función para consultar estudiantes por su edad
void consultarEstudiantesPorEdad(FILE* bin, int edadBuscar) {
    Estudiante estudiante;
    int encontrado = 0; // Bandera para verificar si encontramos estudiantes con esa edad

    // Nos aseguramos de leer desde el inicio del archivo binario
    fseek(bin, 0, SEEK_SET);

    // Leemos el archivo binario estudiante por estudiante
    while (fread(&estudiante, sizeof(Estudiante), 1, bin)) {
        if (estudiante.edad == edadBuscar) {  // Si la edad coincide, imprimimos los datos del estudiante
            imprimirEstudiante(&estudiante);
            encontrado = 1;
        }
    }

    if (!encontrado) {  // Si no encontramos estudiantes con esa edad
        printf("No se encontraron estudiantes con la edad de %d.\n", edadBuscar);
    }
}

// Función para consultar estudiantes por una calificación exacta
void consultarEstudiantesPorCalificacion(FILE* bin, float calificacionExacta) {
    Estudiante estudiante;
    int encontrado = 0; // Bandera para verificar si encontramos estudiantes con esa calificación

    // Nos aseguramos de leer desde el inicio del archivo binario
    fseek(bin, 0, SEEK_SET);

    // Leemos el archivo binario estudiante por estudiante
    while (fread(&estudiante, sizeof(Estudiante), 1, bin)) {
        for (int i = 0; i < MAX_CALIFICACIONES; i++) {
            // Si alguna de las calificaciones coincide, imprimimos los datos del estudiante
            if (estudiante.calificaciones[i] == calificacionExacta) {
                imprimirEstudiante(&estudiante);
                encontrado = 1;
                break;  // Si encontramos la calificación, no seguimos buscando
            }
        }
    }

    if (!encontrado) {  // Si no encontramos estudiantes con esa calificación
        printf("No se encontraron estudiantes con calificación %.2f.\n", calificacionExacta);
    }
}

// Función principal donde se gestionan las consultas
int main() {
    const char* archivoCSV = "estudiantes.csv";     // Nombre del archivo CSV de entrada
    const char* archivoBinario = "estudiantes.dat";  // Nombre del archivo binario de salida

    // Leer los datos del archivo CSV y guardarlos en el archivo binario
    leerYGuardarBinario(archivoCSV, archivoBinario);

    // Abrir el archivo binario para lectura
    FILE* bin = fopen(archivoBinario, "rb");
    if (!bin) {  // Si no se puede abrir el archivo binario, mostramos un error
        printf("Error al abrir el archivo binario.\n");
        return 1;
    }

    int opcion;
    int idBuscar, edadBuscar;
    float calificacionExacta;

    do {
        // Mostrar menú de opciones al usuario
        printf("\nSeleccione una consulta:\n");
        printf("1. Buscar estudiante por ID\n");
        printf("2. Buscar estudiantes por edad\n");
        printf("3. Buscar estudiantes por calificación exacta\n");
        printf("4. Salir\n");
        printf("Opción: ");
        scanf("%d", &opcion);

        // Realizar la acción según la opción seleccionada
        switch (opcion) {
            case 1:
                printf("Ingrese el ID del estudiante: ");
                scanf("%d", &idBuscar);
                consultarEstudiantePorID(bin, idBuscar); // Consultar por ID
                break;
            case 2:
                printf("Ingrese la edad del estudiante: ");
                scanf("%d", &edadBuscar);
                consultarEstudiantesPorEdad(bin, edadBuscar); // Consultar por edad
                break;
            case 3:
                printf("Ingrese la calificación exacta: ");
                scanf("%f", &calificacionExacta);
                consultarEstudiantesPorCalificacion(bin, calificacionExacta); // Consultar por calificación
                break;
            case 4:
                printf("Saliendo...\n");
                break;
            default:
                printf("Opción inválida.\n");
        }
    } while (opcion != 4);  // Repetir hasta que el usuario seleccione la opción 4 (salir)

    fclose(bin);  // Cerrar el archivo binario
    return 0;
}
