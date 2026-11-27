#include <limits.h>
#include <stdio.h>
#include <string.h>

#include "clientes.h"
#include "datos.h"
#include "prestamos.h"
#include "util.h"

/* (base ^ exponente) con multiplicaciones: evita necesitar la libreria math */
static double potencia(double base, int exponente)
{
    double resultado = 1.0;
    int k;

    for (k = 0; k < exponente; k++) {
        resultado *= base;
    }
    return resultado;
}

/* Cuota fija del metodo frances: M = C * i / (1 - (1+i)^-n) */
double prestamos_calcular_cuota(double valor, double avance, int meses,
                                double tasa_anual)
{
    double capital = valor - avance;
    double i = (tasa_anual / 100.0) / 12.0;

    if (meses <= 0) {
        return 0.0;
    }
    if (i == 0.0) {
        return capital / meses;
    }
    return capital * i / (1.0 - 1.0 / potencia(1.0 + i, meses));
}

double prestamos_saldo_actual(const Prestamo *pr)
{
    if (pr->num_pagos > 0) {
        return pr->pagos[pr->num_pagos - 1].saldo;
    }
    return pr->valor - pr->avance;
}

void prestamos_listar(void)
{
    int i;
    int hay = 0;

    printf("\nPrestamos:\n");
    for (i = 0; i < num_prestamos; i++) {
        Cliente *c = datos_buscar_cliente(prestamos[i].cliente_id);
        printf("  %d - %s | %s | Saldo %.2f\n",
               prestamos[i].id,
               (c != NULL) ? c->nombre : "(sin cliente)",
               prestamos[i].vehiculo,
               prestamos_saldo_actual(&prestamos[i]));
        hay = 1;
    }
    if (!hay) {
        printf("  (ninguno)\n");
    }
}

void prestamos_crear(void)
{
    Prestamo pr;
    Cliente *c;
    int id_cliente;
    int i;
    int activos = 0;

    printf("\n--- Crear prestamo ---\n");
    for (i = 0; i < num_clientes; i++) {
        if (!clientes[i].borrado) {
            activos++;
        }
    }
    if (activos == 0) {
        printf("No hay clientes activos. Cree uno primero.\n");
        return;
    }
    if (num_prestamos >= MAX_PRESTAMOS) {
        printf("Limite de prestamos alcanzado.\n");
        return;
    }

    clientes_listar();
    id_cliente = util_leer_entero("Id del cliente: ", 1, INT_MAX);
    c = datos_buscar_cliente(id_cliente);
    if (c == NULL || c->borrado) {
        printf("Cliente no valido.\n");
        return;
    }

    memset(&pr, 0, sizeof pr);
    pr.id = datos_nuevo_id_prestamo();
    pr.cliente_id = id_cliente;

    while (!util_leer_texto(pr.vehiculo, sizeof pr.vehiculo, "Vehiculo: ")) {
        /* se repite hasta que el texto sea valido */
    }
    pr.valor = util_leer_real("Valor del vehiculo: ", 0.01, 1e12);
    pr.avance = util_leer_real("Avance del cliente: ", 0.0, 1e12);
    while (pr.avance >= pr.valor) {
        printf("Error: el avance debe ser menor que el valor del vehiculo.\n");
        pr.avance = util_leer_real("Avance del cliente: ", 0.0, 1e12);
    }
    pr.meses = util_leer_entero("Cantidad de meses: ", 1, MAX_PAGOS);
    pr.tasa_anual = util_leer_real("Tasa de interes anual (%): ", 0.0, 100.0);
    pr.cuota = prestamos_calcular_cuota(pr.valor, pr.avance,
                                        pr.meses, pr.tasa_anual);

    prestamos[num_prestamos++] = pr;
    datos_guardar();
    printf("Prestamo creado. Cuota mensual: %.2f\n", pr.cuota);
}

void prestamos_registrar_pago(void)
{
    Prestamo *pr;
    Cliente *c;
    int id;
    double saldo;
    double interes;
    double monto;
    double capital;
    double tope;
    double i;

    if (num_prestamos == 0) {
        printf("\nNo hay prestamos registrados.\n");
        return;
    }
    prestamos_listar();
    id = util_leer_entero("\nId del prestamo: ", 1, INT_MAX);
    pr = datos_buscar_prestamo(id);
    if (pr == NULL) {
        printf("No existe ese prestamo.\n");
        return;
    }

    saldo = prestamos_saldo_actual(pr);
    if (saldo <= 0.005) {
        printf("Ese prestamo ya esta pagado.\n");
        return;
    }
    if (pr->num_pagos >= pr->meses) {
        printf("Ya se registraron todas las cuotas.\n");
        return;
    }

    i = (pr->tasa_anual / 100.0) / 12.0;
    interes = saldo * i;
    c = datos_buscar_cliente(pr->cliente_id);
    printf("\nPrestamo %d - %s - %s\n", pr->id,
           (c != NULL) ? c->nombre : "(sin cliente)", pr->vehiculo);
    printf("Cuota %d de %d | Saldo actual %.2f | Interes %.2f | Cuota fija %.2f\n",
           pr->num_pagos + 1, pr->meses, saldo, interes, pr->cuota);

    monto = util_leer_real("Monto del pago: ", 0.01, 1e12);
    if (interes > 0.0 && monto < interes) {
        printf("El pago debe cubrir al menos %.2f de intereses.\n", interes);
        return;
    }
    tope = saldo + interes;
    if (monto > tope) {
        printf("El pago supera lo pendiente; se ajusta a %.2f.\n", tope);
        monto = tope;
    }

    capital = monto - interes;
    saldo -= capital;
    if (saldo < 0.005) {
        saldo = 0.0;
    }

    pr->pagos[pr->num_pagos].mes = pr->num_pagos + 1;
    pr->pagos[pr->num_pagos].monto = monto;
    pr->pagos[pr->num_pagos].saldo = saldo;
    pr->num_pagos++;

    datos_guardar();
    printf("Pago registrado. Saldo restante: %.2f\n", saldo);
}
