#include <stdio.h>

#define NUM_PRODUCTOS 5
#define MAX_NOMBRE 20

void ingresarDatos(char nombres[NUM_PRODUCTOS][MAX_NOMBRE],
                   int tiempos[NUM_PRODUCTOS],
                   int recursos[NUM_PRODUCTOS],
                   int cantidades[NUM_PRODUCTOS]);

void mostrarDatos(char nombres[NUM_PRODUCTOS][MAX_NOMBRE],
                   int tiempos[NUM_PRODUCTOS],
                   int recursos[NUM_PRODUCTOS],
                   int cantidades[NUM_PRODUCTOS]);

void calcularTotales(int tiempos[NUM_PRODUCTOS],
                     int recursos[NUM_PRODUCTOS],
                     int cantidades[NUM_PRODUCTOS],
                     int *tiempoTotal,
                     int *recursosTotales);

int compararNombre(char a[], char b[]);
void editarProducto(char nombres[NUM_PRODUCTOS][MAX_NOMBRE],
                    int tiempos[NUM_PRODUCTOS],
                    int recursos[NUM_PRODUCTOS],
                    int cantidades[NUM_PRODUCTOS]);

void eliminarProducto(char nombres[NUM_PRODUCTOS][MAX_NOMBRE],
                      int tiempos[NUM_PRODUCTOS],
                      int recursos[NUM_PRODUCTOS],
                      int cantidades[NUM_PRODUCTOS]);

int main() {
    char nombres[NUM_PRODUCTOS][MAX_NOMBRE];
    int tiempos[NUM_PRODUCTOS];
    int recursos[NUM_PRODUCTOS];
    int cantidades[NUM_PRODUCTOS];

    int tiempoDisponible, recursosDisponibles;
    int tiempoTotal = 0, recursosTotales = 0;

    printf("OPTIMIZACION DE PRODUCCION - FABRICA DE COMPONENTES\n");

    ingresarDatos(nombres, tiempos, recursos, cantidades);

    printf("\nDATOS INGRESADOS:\n");
    mostrarDatos(nombres, tiempos, recursos, cantidades);

    calcularTotales(tiempos, recursos, cantidades, &tiempoTotal, &recursosTotales);

    printf("\nTiempo total requerido: %d horas\n", tiempoTotal);
    printf("Recursos totales necesarios: %d unidades\n", recursosTotales);

    printf("\nIngrese el tiempo disponible en la fabrica: ");
    scanf("%d", &tiempoDisponible);

    printf("Ingrese los recursos disponibles: ");
    scanf("%d", &recursosDisponibles);

    if (tiempoTotal <= tiempoDisponible && recursosTotales <= recursosDisponibles)
        printf("\nSI se puede cumplir con la demanda.\n");
    else
        printf("\nNO se puede cumplir con la demanda.\n");

    int opcion;
    do {
        printf("\nMENU DE OPCIONES\n");
        printf("1. Editar un producto\n");
        printf("2. Eliminar un producto\n");
        printf("3. Mostrar datos\n");
        printf("4. Salir\n");
        printf("Ingrese opcion: ");
        scanf("%d", &opcion);

        if (opcion == 1)
            editarProducto(nombres, tiempos, recursos, cantidades);

        if (opcion == 2)
            eliminarProducto(nombres, tiempos, recursos, cantidades);

        if (opcion == 3)
            mostrarDatos(nombres, tiempos, recursos, cantidades);

    } while (opcion != 4);

    return 0;
}

/*FUNCIONES */

void ingresarDatos(char nombres[NUM_PRODUCTOS][MAX_NOMBRE],
                   int tiempos[NUM_PRODUCTOS],
                   int recursos[NUM_PRODUCTOS],
                   int cantidades[NUM_PRODUCTOS]) {

    for (int i = 0; i < NUM_PRODUCTOS; i++) {
        printf("\nProducto %d\n", i + 1);

        printf("Ingrese nombre (sin espacios): ");
        scanf("%s", nombres[i]);

        printf("Tiempo de fabricacion por unidad (horas): ");
        scanf("%d", &tiempos[i]);

        printf("Recursos requeridos por unidad: ");
        scanf("%d", &recursos[i]);

        printf("Cantidad demandada: ");
        scanf("%d", &cantidades[i]);
    }
}

void mostrarDatos(char nombres[NUM_PRODUCTOS][MAX_NOMBRE],
                   int tiempos[NUM_PRODUCTOS],
                   int recursos[NUM_PRODUCTOS],
                   int cantidades[NUM_PRODUCTOS]) {

    printf("\nProd\tTiempo\tRecursos\tCantidad\tNombre\n");
    for (int i = 0; i < NUM_PRODUCTOS; i++) {
        printf("%d\t%d\t%d\t\t%d\t\t%s\n",
               i + 1, tiempos[i], recursos[i], cantidades[i], nombres[i]);
    }
}

void calcularTotales(int tiempos[NUM_PRODUCTOS],
                     int recursos[NUM_PRODUCTOS],
                     int cantidades[NUM_PRODUCTOS],
                     int *tiempoTotal,
                     int *recursosTotales) {

    int acumT = 0;
    int acumR = 0;

    for (int i = 0; i < NUM_PRODUCTOS; i++) {
        acumT += tiempos[i] * cantidades[i];
        acumR += recursos[i] * cantidades[i];
    }

    *tiempoTotal = acumT;
    *recursosTotales = acumR;
}

int compararNombre(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' || b[i] != '\0') {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return 1;
}

void editarProducto(char nombres[NUM_PRODUCTOS][MAX_NOMBRE],
                    int tiempos[NUM_PRODUCTOS],
                    int recursos[NUM_PRODUCTOS],
                    int cantidades[NUM_PRODUCTOS]) {

    char buscado[MAX_NOMBRE];

    printf("\nIngrese nombre del producto a editar: ");
    scanf("%s", buscado);

    for (int i = 0; i < NUM_PRODUCTOS; i++) {
        if (compararNombre(buscado, nombres[i])) {
            printf("\nProducto encontrado: %s\n", nombres[i]);

            printf("Nuevo nombre: ");
            scanf("%s", nombres[i]);

            printf("Nuevo tiempo: ");
            scanf("%d", &tiempos[i]);

            printf("Nuevos recursos: ");
            scanf("%d", &recursos[i]);

            printf("Nueva cantidad: ");
            scanf("%d", &cantidades[i]);

            return;
        }
    }
    printf("Producto no encontrado.\n");
}

void eliminarProducto(char nombres[NUM_PRODUCTOS][MAX_NOMBRE],
                      int tiempos[NUM_PRODUCTOS],
                      int recursos[NUM_PRODUCTOS],
                      int cantidades[NUM_PRODUCTOS]) {

    char buscado[MAX_NOMBRE];

    printf("\nIngrese nombre del producto a eliminar: ");
    scanf("%s", buscado);

    for (int i = 0; i < NUM_PRODUCTOS; i++) {
        if (compararNombre(buscado, nombres[i])) {

            nombres[i][0] = '\0'; // elimina nombre 
            tiempos[i] = 0;
            recursos[i] = 0;
            cantidades[i] = 0;

            printf("Producto eliminado.\n");
            return;
        }
    }
    printf("Producto no encontrado.\n");
}