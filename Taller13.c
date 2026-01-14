#include <stdio.h>
#include <string.h>

#define ARCH_VEHICULOS "vehiculos.txt"
#define ARCH_VENTAS "ventas.txt"

/* ===== ESTRUCTURAS ===== */

struct Vehiculo {
    int id;
    char marca[20];
    char tipo[20];
    char estado[10];
    float precio;
    int disponible;
};

struct Venta {
    char cliente[50];
    int idVehiculo;
    float precioVenta;
};

/* ===== PROTOTIPOS ===== */

void registrarVehiculo();
void mostrarVehiculos();
void buscarVehiculos();
void registrarVentaVehiculo();
void marcarVehiculoVendido(int id);
void limpiarInventario();

/* VALIDACIONES SIMPLES */
void leerTextoSinNumeros(char texto[]);
float leerPrecio();

/* ===== MAIN ===== */

int main() {
    int opcion;

    do {
        printf("\n=== CONCESIONARIA RUEDAS DE ORO ===\n");
        printf("1. Registrar vehiculo\n");
        printf("2. Mostrar inventario\n");
        printf("3. Buscar vehiculos\n");
        printf("4. Registrar venta\n");
        printf("5. Limpiar inventario\n");
        printf("0. Salir\n");
        printf("Opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1: registrarVehiculo(); break;
            case 2: mostrarVehiculos(); break;
            case 3: buscarVehiculos(); break;
            case 4: registrarVentaVehiculo(); break;
            case 5: limpiarInventario(); break;
            case 0: printf("Saliendo del sistema...\n"); break;
            default: printf("Opcion incorrecta.\n");
        }
    } while (opcion != 0);

    return 0;
}

/* ===== REGISTRAR VEHICULO ===== */

void registrarVehiculo() {
    FILE *archivo;
    struct Vehiculo v;

    archivo = fopen(ARCH_VEHICULOS, "a");
    if (archivo == NULL) {
        printf("Error al abrir archivo.\n");
        return;
    }

    printf("ID del vehiculo: ");
    scanf("%d", &v.id);
    while (getchar() != '\n');

    printf("Marca (solo letras): ");
    leerTextoSinNumeros(v.marca);

    printf("Tipo (solo letras): ");
    leerTextoSinNumeros(v.tipo);

    printf("Estado (nuevo/usado): ");
    leerTextoSinNumeros(v.estado);

    printf("Precio: ");
    v.precio = leerPrecio();

    v.disponible = 1;

    fprintf(archivo, "%d %s %s %s %.2f %d\n",
            v.id, v.marca, v.tipo, v.estado, v.precio, v.disponible);

    fclose(archivo);
    printf("Vehiculo registrado correctamente.\n");
}

/* ===== MOSTRAR INVENTARIO ===== */

void mostrarVehiculos() {
    FILE *archivo;
    struct Vehiculo v;

    archivo = fopen(ARCH_VEHICULOS, "r");
    if (archivo == NULL) {
        printf("Inventario vacio.\n");
        return;
    }

    printf("\n--- INVENTARIO ---\n");

    while (fscanf(archivo, "%d %s %s %s %f %d",
                  &v.id, v.marca, v.tipo, v.estado,
                  &v.precio, &v.disponible) == 6) {

        printf("ID: %d | Marca: %s | Precio: %.2f | ",
               v.id, v.marca, v.precio);

        if (v.disponible)
            printf("Disponible\n");
        else
            printf("Vendido\n");
    }

    fclose(archivo);
}

/* ===== BUSCAR VEHICULOS ===== */

void buscarVehiculos() {
    FILE *archivo;
    struct Vehiculo v;
    char marca[20];
    float presupuesto;
    int encontrado = 0;

    archivo = fopen(ARCH_VEHICULOS, "r");
    if (archivo == NULL) {
        printf("Inventario no disponible.\n");
        return;
    }

    printf("Marca a buscar: ");
    leerTextoSinNumeros(marca);

    printf("Presupuesto maximo: ");
    presupuesto = leerPrecio();

    while (fscanf(archivo, "%d %s %s %s %f %d",
                  &v.id, v.marca, v.tipo, v.estado,
                  &v.precio, &v.disponible) == 6) {

        if (v.disponible &&
            strcmp(v.marca, marca) == 0 &&
            v.precio <= presupuesto) {

            printf("ID: %d | Tipo: %s | Precio: %.2f\n",
                   v.id, v.tipo, v.precio);
            encontrado = 1;
        }
    }

    if (!encontrado)
        printf("No se encontraron vehiculos.\n");

    fclose(archivo);
}

/* ===== REGISTRAR VENTA ===== */

void registrarVentaVehiculo() {
    struct Venta venta;
    FILE *archivo;

    printf("Nombre del cliente: ");
    leerTextoSinNumeros(venta.cliente);

    printf("ID del vehiculo vendido: ");
    scanf("%d", &venta.idVehiculo);

    printf("Precio de venta: ");
    venta.precioVenta = leerPrecio();

    archivo = fopen(ARCH_VENTAS, "a");
    if (archivo == NULL) {
        printf("Error al guardar venta.\n");
        return;
    }

    fprintf(archivo, "%s %d %.2f\n",
            venta.cliente, venta.idVehiculo, venta.precioVenta);

    fclose(archivo);

    marcarVehiculoVendido(venta.idVehiculo);
    printf("Venta registrada correctamente.\n");
}

/* ===== MARCAR VENDIDO ===== */

void marcarVehiculoVendido(int idBuscado) {
    FILE *archivo = fopen(ARCH_VEHICULOS, "r");
    FILE *temp = fopen("temp.txt", "w");
    struct Vehiculo v;

    if (archivo == NULL || temp == NULL) return;

    while (fscanf(archivo, "%d %s %s %s %f %d",
                  &v.id, v.marca, v.tipo, v.estado,
                  &v.precio, &v.disponible) == 6) {

        if (v.id == idBuscado)
            v.disponible = 0;

        fprintf(temp, "%d %s %s %s %.2f %d\n",
                v.id, v.marca, v.tipo, v.estado,
                v.precio, v.disponible);
    }

    fclose(archivo);
    fclose(temp);

    remove(ARCH_VEHICULOS);
    rename("temp.txt", ARCH_VEHICULOS);
}

/* ===== LIMPIAR INVENTARIO ===== */

void limpiarInventario() {
    FILE *archivo;
    char op;

    printf("¿Desea borrar TODO el inventario? (s/n): ");
    scanf(" %c", &op);

    if (op == 's' || op == 'S') {
        archivo = fopen(ARCH_VEHICULOS, "w");
        fclose(archivo);
        printf("Inventario eliminado.\n");
    }
}

/* ===== VALIDACIONES SIMPLES ===== */

void leerTextoSinNumeros(char texto[]) {
    int i, valido;

    do {
        valido = 1;
        scanf("%s", texto);

        for (i = 0; texto[i] != '\0'; i++) {
            if (texto[i] >= '0' && texto[i] <= '9') {
                valido = 0;
                printf("Error: no se permiten numeros. Intente otra vez: ");
                break;
            }
        }
    } while (!valido);
}

float leerPrecio() {
    float num;

    while (scanf("%f", &num) != 1) {
        printf("Error: ingrese solo numeros: ");
        while (getchar() != '\n'); /* limpiar buffer */
    }

    return num;
}
