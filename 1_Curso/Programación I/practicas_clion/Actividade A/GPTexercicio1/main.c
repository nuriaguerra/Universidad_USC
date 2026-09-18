#include <stdio.h>

// Definimos la estructura Product
typedef struct {
    int productId;      // Identificador del producto
    char name[50];      // Nombre del producto
    double price;       // Precio del producto
} Product;

// Prototipo de la función getProductDetails
int getProductDetails(FILE *binaryFile, int searchId, Product *result);

int main() {
    const char *csvFileName = "products.csv";
    const char *binaryFileName = "products.bin";

    // Abrimos el archivo CSV para lectura
    FILE *csvFile = fopen(csvFileName, "r");
    if (csvFile == NULL) {
        printf("Error: No se pudo abrir el archivo CSV.\n");
        return 1;
    }

    // Abrimos el archivo binario para escritura
    FILE *binaryFile = fopen(binaryFileName, "wb");
    if (binaryFile == NULL) {
        printf("Error: No se pudo crear el archivo binario.\n");
        fclose(csvFile);
        return 1;
    }

    // Ignoramos la cabecera del archivo CSV
    char line[100];
    fgets(line, sizeof(line), csvFile);

    // Leemos cada línea del CSV, extraemos los datos y los escribimos en el archivo binario
    while (fgets(line, sizeof(line), csvFile)) {
        Product product;
        sscanf(line, "%d,%49[^,],%lf", &product.productId, product.name, &product.price);
        fwrite(&product, sizeof(Product), 1, binaryFile);
    }

    // Cerramos los archivos CSV y binario después de la carga
    fclose(csvFile);
    fclose(binaryFile);

    printf("Datos cargados en el archivo binario.\n");

    // Abrimos el archivo binario para lectura en el momento de la búsqueda
    binaryFile = fopen(binaryFileName, "rb");
    if (binaryFile == NULL) {
        printf("Error: No se pudo abrir el archivo binario para lectura.\n");
        return 1;
    }

    // Interacción con el usuario para buscar productos por ID
    double totalPrice = 0.0; // Precio total de los productos seleccionados
    int searchId;

    printf("Ingrese el ID del producto que desea buscar (0 para terminar): ");
    while (scanf("%d", &searchId) == 1 && searchId != 0) {
        Product foundProduct;

        // Buscar el producto en el archivo binario usando el puntero del archivo
        if (getProductDetails(binaryFile, searchId, &foundProduct)) {
            printf("Nombre: %s, Precio: $%.2f\n", foundProduct.name, foundProduct.price);
            totalPrice += foundProduct.price; // Sumar al precio total
        } else {
            printf("Error: Producto con ID %d no encontrado.\n", searchId);
        }

        printf("\nIngrese otro ID (0 para terminar): ");
    }

    // Mostrar el precio total de los productos seleccionados
    printf("\nPrecio total de los productos seleccionados: $%.2f\n", totalPrice);

    // Cerrar el archivo binario después de la búsqueda
    fclose(binaryFile);

    return 0;
}

// Función para buscar un producto en el archivo binario
int getProductDetails(FILE *binaryFile, int searchId, Product *result) {
    Product temp;
    // Leemos el archivo binario hasta encontrar el producto o llegar al final
    while (fread(&temp, sizeof(Product), 1, binaryFile)) {
        if (temp.productId == searchId) { // Producto encontrado
            *result = temp; // Copiar los datos a la estructura result
            return 1; // Producto encontrado
        }
    }
    return 0; // Producto no encontrado
}
