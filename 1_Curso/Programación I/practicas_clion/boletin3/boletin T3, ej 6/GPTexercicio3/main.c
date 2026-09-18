#include <stdio.h>

#define MAX_ESTUDIANTES 100  // Máximo número de estudiantes

typedef struct {
    int id;
    char nombre[100];
    int edad;
    float calificaciones[3];
} Estudiante;

// Función para leer los datos y guardarlos en binario
int leerYGuardarBinario(const char *nombreCSV, const char *nombreBinario) {
    FILE *archivoCSV = fopen(nombreCSV, "r");
    if (archivoCSV == NULL) {
        printf("Error al abrir el archivo CSV.\n");
        return -1;
    }

    Estudiante estudiantes[MAX_ESTUDIANTES];
    int i = 0;
    char encabezado[256];

    // Leer y omitir el encabezado
    fgets(encabezado, sizeof(encabezado), archivoCSV);

    // Leer los datos del archivo CSV
    while (fscanf(archivoCSV, "%d,%99[^,],%d,%f,%f,%f", &estudiantes[i].id, estudiantes[i].nombre,
            &estudiantes[i].edad, &estudiantes[i].calificaciones[0], &estudiantes[i].calificaciones[1], &estudiantes[i].calificaciones[2]) != EOF) {
        i++;
        if (i >= MAX_ESTUDIANTES) break;  // Limitar el número de estudiantes
    }

    fclose(archivoCSV);

    // Guardar los datos en el archivo binario
    FILE *archivoBinario = fopen(nombreBinario, "wb");
    if (archivoBinario == NULL) {
        printf("Error al crear el archivo binario.\n");
        return -1;
    }

    fwrite(estudiantes, sizeof(Estudiante), i, archivoBinario);
    fclose(archivoBinario);

    return i;  // Devuelve el número de estudiantes guardados
}

// Función para consultar un estudiante por ID
void consultarEstudiantePorID(int id, const char *nombreBinario) {
    FILE *archivoBinario = fopen(nombreBinario, "rb");
    if (archivoBinario == NULL) {
        printf("Error al abrir el archivo binario.\n");
        return;
    }

    Estudiante estudiante;
    int encontrado = 0;
    while (fread(&estudiante, sizeof(Estudiante), 1, archivoBinario)) {
        if (estudiante.id == id) {
            printf("Estudiante encontrado: ID=%d, Nombre=%s, Edad=%d, Calificaciones=%.2f, %.2f, %.2f\n",
                    estudiante.id, estudiante.nombre, estudiante.edad, estudiante.calificaciones[0],
                    estudiante.calificaciones[1], estudiante.calificaciones[2]);
            encontrado = 1;
            break;
        }
    }

    if (!encontrado) {
        printf("No se encontró un estudiante con el ID %d.\n", id);
    }

    fclose(archivoBinario);
}

// Función para consultar estudiantes por edad
void consultarEstudiantesPorEdad(int edad, const char *nombreBinario) {
    FILE *archivoBinario = fopen(nombreBinario, "rb");
    if (archivoBinario == NULL) {
        printf("Error al abrir el archivo binario.\n");
        return;
    }

    Estudiante estudiante;
    int encontrado = 0;
    while (fread(&estudiante, sizeof(Estudiante), 1, archivoBinario)) {
        if (estudiante.edad == edad) {
            printf("Estudiante encontrado: ID=%d, Nombre=%s, Edad=%d, Calificaciones=%.2f, %.2f, %.2f\n",
                    estudiante.id, estudiante.nombre, estudiante.edad, estudiante.calificaciones[0],
                    estudiante.calificaciones[1], estudiante.calificaciones[2]);
            encontrado = 1;
        }
    }

    if (!encontrado) {
        printf("No se encontraron estudiantes con esa edad.\n");
    }

    fclose(archivoBinario);
}

// Función para consultar estudiantes por calificación
void consultarEstudiantesPorCalificacion(float calificacion, const char *nombreBinario) {
    FILE *archivoBinario = fopen(nombreBinario, "rb");
    if (archivoBinario == NULL) {
        printf("Error al abrir el archivo binario.\n");
        return;
    }

    Estudiante estudiante;
    int encontrado = 0;
    while (fread(&estudiante, sizeof(Estudiante), 1, archivoBinario)) {
        for (int i = 0; i < 3; i++) {
            if (estudiante.calificaciones[i] == calificacion) {
                printf("Estudiante encontrado: ID=%d, Nombre=%s, Edad=%d, Calificaciones=%.2f, %.2f, %.2f\n",
                        estudiante.id, estudiante.nombre, estudiante.edad, estudiante.calificaciones[0],
                        estudiante.calificaciones[1], estudiante.calificaciones[2]);
                encontrado = 1;
                break;
            }
        }
    }

    if (!encontrado) {
        printf("No se encontraron estudiantes con esa calificación.\n");
    }

    fclose(archivoBinario);
}

int main() {
    const char *nombreCSV = "estudiantes.csv";
    const char *nombreBinario = "estudiantes.dat";

    // Crear o modificar el archivo binario
    int resultado = leerYGuardarBinario(nombreCSV, nombreBinario);
    if (resultado > 0) {
        printf("Los datos han sido guardados exitosamente en el archivo binario.\n");
    } else {
        printf("Hubo un error al guardar los datos en el archivo binario.\n");
    }

    // Bucle del menú y las consultas
    int opcion;

    do {
        // Mostrar menú de opciones
        printf("\nSeleccione el tipo de búsqueda:\n");
        printf("1. Buscar por ID\n");
        printf("2. Buscar por calificación\n");
        printf("3. Buscar por edad\n");
        printf("4. Salir\n");
        printf("Ingrese su opción (1, 2, 3 o 4): ");
        scanf("%d", &opcion);

        if (opcion == 1) {
            // Buscar por ID
            int idBusqueda;
            printf("Ingrese el ID del estudiante a consultar: ");
            scanf("%d", &idBusqueda);  // Leer el ID del estudiante

            consultarEstudiantePorID(idBusqueda, nombreBinario);
        } else if (opcion == 2) {
            // Buscar por calificación
            float calificacionBusqueda;
            printf("Ingrese la calificación a consultar: ");
            scanf("%f", &calificacionBusqueda);  // Leer la calificación a consultar

            consultarEstudiantesPorCalificacion(calificacionBusqueda, nombreBinario);
        } else if (opcion == 3) {
            // Buscar por edad
            int edadBusqueda;
            printf("Ingrese la edad a consultar: ");
            scanf("%d", &edadBusqueda);  // Leer la edad a consultar

            consultarEstudiantesPorEdad(edadBusqueda, nombreBinario);
        } else if (opcion == 4) {
            // Salir del programa
            printf("Saliendo del programa...\n");
        } else {
            // Opción no válida
            printf("Opción no válida. Intente nuevamente.\n");
        }

    } while (opcion != 4);  // Continuar hasta que el usuario seleccione la opción 4 (salir)

    return 0;
}

