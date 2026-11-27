#ifndef PRESTAMOS_H
#define PRESTAMOS_H

#include "datos.h"

double prestamos_calcular_cuota(double valor, double avance, int meses,
                                double tasa_anual);
double prestamos_saldo_actual(const Prestamo *pr);
void prestamos_crear(void);
void prestamos_listar(void);
void prestamos_registrar_pago(void);

#endif
