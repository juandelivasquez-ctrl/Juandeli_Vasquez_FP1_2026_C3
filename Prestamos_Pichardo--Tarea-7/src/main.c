#include <stdio.h>

#include "clientes.h"
#include "datos.h"
#include "prestamos.h"
#include "reportes.h"
#include "util.h"

static void menu_clientes(void)
{
    int op;

    for (;;) {
        printf("\n--- Clientes ---\n");
        printf("1) Crear\n2) Modificar\n3) Borrar\n4) Volver\n");
        op = util_leer_entero("Opcion: ", 1, 4);
        if (op == 1) {
            clientes_crear();
        } else if (op == 2) {
            clientes_modificar();
        } else if (op == 3) {
            clientes_borrar();
        } else {
            return;
        }
    }
}

static void menu_prestamos(void)
{
    int op;

    for (;;) {
        printf("\n--- Prestamos ---\n");
        printf("1) Crear\n2) Volver\n");
        op = util_leer_entero("Opcion: ", 1, 2);
        if (op == 1) {
            prestamos_crear();
        } else {
            return;
        }
    }
}

static void menu_pagos(void)
{
    int op;

    for (;;) {
        printf("\n--- Pagos ---\n");
        printf("1) Registrar pago\n2) Volver\n");
        op = util_leer_entero("Opcion: ", 1, 2);
        if (op == 1) {
            prestamos_registrar_pago();
        } else {
            return;
        }
    }
}

static void menu_reportes(void)
{
    int op;

    for (;;) {
        printf("\n--- Reportes ---\n");
        printf("1) Listar clientes\n");
        printf("2) Prestamos por cliente\n");
        printf("3) Pagos y saldos por prestamo\n");
        printf("4) Volver\n");
        op = util_leer_entero("Opcion: ", 1, 4);
        if (op == 1) {
            clientes_listar();
        } else if (op == 2) {
            reportes_prestamos_por_cliente();
        } else if (op == 3) {
            reportes_pagos_por_prestamo();
        } else {
            return;
        }
    }
}

int main(void)
{
    int op;

    printf("=== Prestamos Pichardo ===\n");
    datos_cargar();

    for (;;) {
        printf("\n--- Menu principal ---\n");
        printf("1) Clientes\n");
        printf("2) Prestamos\n");
        printf("3) Pagos\n");
        printf("4) Reportes\n");
        printf("5) Salir\n");
        op = util_leer_entero("Opcion: ", 1, 5);

        if (op == 1) {
            menu_clientes();
        } else if (op == 2) {
            menu_prestamos();
        } else if (op == 3) {
            menu_pagos();
        } else if (op == 4) {
            menu_reportes();
        } else {
            printf("Hasta luego.\n");
            return 0;
        }
    }
}
