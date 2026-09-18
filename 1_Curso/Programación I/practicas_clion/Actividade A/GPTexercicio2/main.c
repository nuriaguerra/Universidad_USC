#include <stdio.h>
#include <ctype.h>  // Para isdigit()
#include <string.h> // Para strlen()

// Definir una estructura para almacenar los datos de una línea de registro
typedef struct {
    char date[11];       // Fecha en formato YYYY-MM-DD
    float open;          // Precio de apertura
    float high;          // Precio más alto del día
    float low;           // Precio más bajo del día
    float close;         // Precio de cierre
    float adj_close;     // Precio ajustado de cierre
    int volume;          // Volumen de acciones transaccionadas
} StockData;

// Función para validar si una fecha tiene el formato correcto: YYYY-MM-DD
int is_valid_date(const char *date) {
    if (strlen(date) != 10) {
        return 0;  // Fecha inválida si no tiene exactamente 10 caracteres
    }

    // Verificar el formato: YYYY-MM-DD (con guiones en las posiciones correctas)
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (date[i] != '-') {
                return 0;  // Los guiones deben estar en las posiciones 4 y 7
            }
        } else {
            if (!isdigit(date[i])) {
                return 0;  // Los demás caracteres deben ser dígitos
            }
        }
    }

    return 1;  // La fecha es válida si pasa todas las comprobaciones
}

// Función para leer los datos del archivo CSV y almacenarlos en un archivo binario
void load_data_from_csv(const char *csv_filename, const char *bin_filename) {
    FILE *csv_file = fopen(csv_filename, "r");  // Abrir archivo CSV en modo lectura
    if (csv_file == NULL) {
        printf("Error al abrir el archivo CSV.\n");
        return;
    }

    FILE *bin_file = fopen(bin_filename, "wb");  // Abrir archivo binario en modo escritura
    if (bin_file == NULL) {
        printf("Error al crear el archivo binario.\n");
        fclose(csv_file);
        return;
    }

    char line[256];  // Buffer para almacenar cada línea leída

    // Leer la primera línea (encabezados) y descartarla
    fgets(line, sizeof(line), csv_file);  // Esta línea lee y descarta el encabezado del archivo CSV

    // Leer las líneas de datos del archivo CSV y escribir en el archivo binario
    while (fgets(line, sizeof(line), csv_file)) {
        StockData data;
        // Leer y extraer los valores de cada columna
        sscanf(line, "%10s,%f,%f,%f,%f,%f,%d", data.date, &data.open, &data.high, &data.low, &data.close, &data.adj_close, &data.volume);
        // Escribir el registro en el archivo binario
        fwrite(&data, sizeof(StockData), 1, bin_file);
    }

    printf("Datos cargados exitosamente al archivo binario.\n");

    fclose(csv_file);
    fclose(bin_file);
}

// Función para comparar dos fechas en formato YYYY-MM-DD
int compare_dates(const char *date1, const char *date2) {
    for (int i = 0; i < 10; i++) {
        if (date1[i] < date2[i]) return -1;  // Si date1 es menor que date2
        if (date1[i] > date2[i]) return 1;   // Si date1 es mayor que date2
    }
    return 0;  // Las fechas son iguales
}

// Función para encontrar el precio de cierre más alto dentro de un rango de fechas
void highest_close_in_range(StockData *data, int count, const char *start_date, const char *end_date) {
    float highest = -1.0;
    int found = 0;

    for (int i = 0; i < count; i++) {
        // Comparar si la fecha está dentro del rango
        if (compare_dates(data[i].date, start_date) >= 0 && compare_dates(data[i].date, end_date) <= 0) {
            if (data[i].close > highest) {
                highest = data[i].close;
            }
            found = 1;
        }
    }

    if (found) {
        printf("El precio de cierre más alto en el rango de fechas es: %.2f\n", highest);
    } else {
        printf("No se encontraron registros en el rango de fechas proporcionado.\n");
    }
}

// Función para calcular el volumen promedio dentro de un rango de fechas
void average_volume_in_range(StockData *data, int count, const char *start_date, const char *end_date) {
    int total_volume = 0, num_records = 0;

    for (int i = 0; i < count; i++) {
        // Comparar si la fecha está dentro del rango
        if (compare_dates(data[i].date, start_date) >= 0 && compare_dates(data[i].date, end_date) <= 0) {
            total_volume += data[i].volume;
            num_records++;
        }
    }

    if (num_records > 0) {
        printf("El volumen promedio en el rango de fechas es: %.2f\n", (float)total_volume / num_records);
    } else {
        printf("No se encontraron registros en el rango de fechas proporcionado.\n");
    }
}

// Función para verificar si el precio de cierre en una fecha específica es mayor que un valor dado
void check_close_price(StockData *data, int count, const char *date, float price) {
    int found = 0;

    for (int i = 0; i < count; i++) {
        // Comparar si la fecha coincide
        if (compare_dates(data[i].date, date) == 0) {
            if (data[i].close > price) {
                printf("El precio de cierre en %s es mayor que %.2f\n", date, price);
            } else {
                printf("El precio de cierre en %s no es mayor que %.2f\n", date, price);
            }
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("No se encontró registro para la fecha proporcionada.\n");
    }
}

// Función principal
int main() {
    // Definir el nombre del archivo CSV y del archivo binario
    const char *csv_filename = "SLVM.csv";
    const char *bin_filename = "SLVM.dat";

    // Cargar los datos del archivo CSV al archivo binario
    load_data_from_csv(csv_filename, bin_filename);

    // Definir un arreglo para almacenar los datos leídos del archivo binario
    StockData data_array[649];
    int record_count = 0;

    // Cargar los datos desde el archivo binario
    FILE *bin_file = fopen(bin_filename, "rb");
    if (bin_file != NULL) {
        while (fread(&data_array[record_count], sizeof(StockData), 1, bin_file) == 1) {
            record_count++;
        }
        fclose(bin_file);
    }

    // Menú de opciones para realizar consultas
    int choice;
    do {
        printf("\nMenú de opciones:\n");
        printf("1. Obtener el precio de cierre mayor dentro de un rango de fechas\n");
        printf("2. Calcular el volumen promedio de transacciones dentro de un rango de fechas\n");
        printf("3. Verificar si el precio de cierre de una fecha específica es mayor que un valor dado\n");
        printf("4. Salir\n");
        printf("Ingrese su opción: ");
        scanf("%d", &choice);

        if (choice == 1) {
            char start_date[11], end_date[11];
            printf("Ingrese la fecha de inicio (YYYY-MM-DD): ");
            scanf("%s", start_date);
            if (!is_valid_date(start_date)) {
                printf("Fecha de inicio inválida. El formato debe ser YYYY-MM-DD.\n");
                continue;
            }
            printf("Ingrese la fecha de fin (YYYY-MM-DD): ");
            scanf("%s", end_date);
            if (!is_valid_date(end_date)) {
                printf("Fecha de fin inválida. El formato debe ser YYYY-MM-DD.\n");
                continue;
            }
            highest_close_in_range(data_array, record_count, start_date, end_date);
        } else if (choice == 2) {
            char start_date[11], end_date[11];
            printf("Ingrese la fecha de inicio (YYYY-MM-DD): ");
            scanf("%s", start_date);
            if (!is_valid_date(start_date)) {
                printf("Fecha de inicio inválida. El formato debe ser YYYY-MM-DD.\n");
                continue;
            }
            printf("Ingrese la fecha de fin (YYYY-MM-DD): ");
            scanf("%s", end_date);
            if (!is_valid_date(end_date)) {
                printf("Fecha de fin inválida. El formato debe ser YYYY-MM-DD.\n");
                continue;
            }
            average_volume_in_range(data_array, record_count, start_date, end_date);
        } else if (choice == 3) {
            char date[11];
            float price;
            printf("Ingrese la fecha (YYYY-MM-DD): ");
            scanf("%s", date);
            if (!is_valid_date(date)) {
                printf("Fecha inválida. El formato debe ser YYYY-MM-DD.\n");
                continue;
            }
            printf("Ingrese el valor de precio de cierre: ");
            scanf("%f", &price);
            check_close_price(data_array, record_count, date, price);
        } else if (choice == 4) {
            printf("Saliendo del programa...\n");
        } else {
            printf("Opción no válida, intente de nuevo.\n");
        }
    } while (choice != 4);

    return 0;
}
