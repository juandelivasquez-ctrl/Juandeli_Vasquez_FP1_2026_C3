#ifndef DATOS_H
#define DATOS_H

/* Limites sencillos del programa */
#define MAX_CLIENTES 100
#define MAX_PRESTAMOS 100
#define MAX_PAGOS 360
#define MAX_TEXTO 100
#define ARCHIVO_DATOS "datos.json"

/* Un pago real registrado para una cuota */
typedef struct {
    int mes;
    double monto;
    double saldo;
} Pago;

/* El valor del vehiculo es un solo dato: su precio */
typedef struct {
    int id;
    int cliente_id;
    char vehiculo[MAX_TEXTO];
    double valor;
    double avance;
    int meses;
    double tasa_anual;
    double cuota;
    Pago pagos[MAX_PAGOS];
    int num_pagos;
} Prestamo;

typedef struct {
    int id;
    char nombre[MAX_TEXTO];
    int borrado;   /* 0 = activo, 1 = borrado logico */
} Cliente;

/* Estado en memoria, compartido por todos los modulos */
extern Cliente clientes[MAX_CLIENTES];
extern int num_clientes;
extern Prestamo prestamos[MAX_PRESTAMOS];
extern int num_prestamos;

void datos_cargar(void);
void datos_guardar(void);
int datos_nuevo_id_cliente(void);
int datos_nuevo_id_prestamo(void);
Cliente *datos_buscar_cliente(int id);
Prestamo *datos_buscar_prestamo(int id);

#endif
