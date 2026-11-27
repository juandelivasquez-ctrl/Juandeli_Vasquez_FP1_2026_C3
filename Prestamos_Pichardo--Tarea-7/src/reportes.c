#include <limits.h>
#include <stdio.h>

#include "clientes.h"
#include "datos.h"
#include "prestamos.h"
#include "reportes.h"
#include "util.h"

void reportes_prestamos_por_cliente(void)
{
    int id;
    int i;
    int hay = 0;
    Cliente *c;

    printf("\n--- Prestamos por cliente ---\n");
    if (num_clientes == 0) {
        printf("No hay clientes registrados.\n");
        return;
    }
    clientes_listar();
    id = util_leer_entero("Id del cliente: ", 1, INT_MAX);
    c = datos_buscar_cliente(id);
    if (c == NULL || c->borrado) {
        printf("Ese cliente no existe o esta borrado.\n");
        return;
    }

    printf("\nPrestamos de %s:\n", c->nombre);
    for (i = 0; i < num_prestamos; i++) {
        Prestamo *pr = &prestamos[i];
        if (pr->cliente_id != id) {
            continue;
        }
        printf("\n  Prestamo %d\n", pr->id);
        printf("  Vehiculo:          %s\n", pr->vehiculo);
        printf("  Valor:             %.2f\n", pr->valor);
        printf("  Avance:            %.2f\n", pr->avance);
        printf("  Capital financiado: %.2f\n", pr->valor - pr->avance);
        printf("  Meses:             %d\n", pr->meses);
        printf("  Tasa anual:        %.2f %%\n", pr->tasa_anual);
        printf("  Cuota fija:        %.2f\n", pr->cuota);
        printf("  Saldo actual:      %.2f\n", prestamos_saldo_actual(pr));
        printf("  Pagos registrados: %d\n", pr->num_pagos);
        hay = 1;
    }
    if (!hay) {
        printf("  (ninguno)\n");
    }
}

void reportes_pagos_por_prestamo(void)
{
    Prestamo *pr;
    int id;
    int mes;
    double saldo;
    double interes;
    double capital;
    double i;

    printf("\n--- Pagos y saldos por prestamo ---\n");
    if (num_prestamos == 0) {
        printf("No hay prestamos registrados.\n");
        return;
    }
    prestamos_listar();
    id = util_leer_entero("Id del prestamo: ", 1, INT_MAX);
    pr = datos_buscar_prestamo(id);
    if (pr == NULL) {
        printf("No existe ese prestamo.\n");
        return;
    }

    printf("\nPrestamo %d | %s | Valor %.2f | Avance %.2f\n",
           pr->id, pr->vehiculo, pr->valor, pr->avance);
    printf("Meses %d | Tasa anual %.2f %% | Cuota fija %.2f\n",
           pr->meses, pr->tasa_anual, pr->cuota);
    printf("\n Mes | Cuota prog. |     Pago |     Saldo\n");
    printf("-----+-------------+----------+------------\n");

    i = (pr->tasa_anual / 100.0) / 12.0;
    saldo = pr->valor - pr->avance;

    for (mes = 1; mes <= pr->meses; mes++) {
        if (mes <= pr->num_pagos) {
            Pago *pago = &pr->pagos[mes - 1];
            printf(" %3d | %11.2f | %8.2f | %10.2f\n",
                   mes, pr->cuota, pago->monto, pago->saldo);
            saldo = pago->saldo;
        } else {
            if (saldo > 0.0) {
                interes = saldo * i;
                capital = pr->cuota - interes;
                if (capital > saldo) {
                    capital = saldo;
                }
                saldo -= capital;
                if (saldo < 0.005) {
                    saldo = 0.0;
                }
            }
            printf(" %3d | %11.2f | %8s | %10.2f\n",
                   mes, pr->cuota, "sin pago", saldo);
        }
    }
}
