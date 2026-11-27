#include <limits.h>
#include <stdio.h>
#include <string.h>

#include "clientes.h"
#include "datos.h"
#include "util.h"

void clientes_crear(void)
{
    Cliente c;

    printf("\n--- Crear cliente ---\n");
    if (num_clientes >= MAX_CLIENTES) {
        printf("Limite de clientes alcanzado.\n");
        return;
    }

    memset(&c, 0, sizeof c);
    c.id = datos_nuevo_id_cliente();
    while (!util_leer_texto(c.nombre, sizeof c.nombre, "Nombre: ")) {
        /* se repite hasta que el texto sea valido */
    }
    c.borrado = 0;
    clientes[num_clientes++] = c;
    datos_guardar();
    printf("Cliente creado con id %d.\n", c.id);
}

void clientes_modificar(void)
{
    int id;
    char nombre[MAX_TEXTO];
    Cliente *c;

    printf("\n--- Modificar cliente ---\n");
    if (num_clientes == 0) {
        printf("No hay clientes registrados.\n");
        return;
    }
    clientes_listar();
    id = util_leer_entero("Id del cliente a modificar: ", 1, INT_MAX);
    c = datos_buscar_cliente(id);
    if (c == NULL || c->borrado) {
        printf("Ese cliente no existe o esta borrado.\n");
        return;
    }

    while (!util_leer_texto(nombre, sizeof nombre, "Nuevo nombre: ")) {
        /* se repite hasta que el texto sea valido */
    }
    strcpy(c->nombre, nombre);
    datos_guardar();
    printf("Cliente modificado.\n");
}

void clientes_borrar(void)
{
    int id;
    Cliente *c;

    printf("\n--- Borrar cliente ---\n");
    if (num_clientes == 0) {
        printf("No hay clientes registrados.\n");
        return;
    }
    clientes_listar();
    id = util_leer_entero("Id del cliente a borrar: ", 1, INT_MAX);
    c = datos_buscar_cliente(id);
    if (c == NULL || c->borrado) {
        printf("Ese cliente no existe o ya esta borrado.\n");
        return;
    }

    c->borrado = 1;
    datos_guardar();
    printf("Cliente marcado como borrado (sigue en el archivo).\n");
}

void clientes_listar(void)
{
    int i;
    int hay = 0;

    printf("\nClientes activos:\n");
    for (i = 0; i < num_clientes; i++) {
        if (!clientes[i].borrado) {
            printf("  %d - %s\n", clientes[i].id, clientes[i].nombre);
            hay = 1;
        }
    }
    if (!hay) {
        printf("  (ninguno)\n");
    }
}
