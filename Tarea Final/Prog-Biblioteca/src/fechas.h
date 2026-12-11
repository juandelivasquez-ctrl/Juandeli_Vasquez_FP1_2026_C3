#ifndef FECHAS_H
#define FECHAS_H

#include "modelo.h"

int es_bisiesto(int anio);
int dias_del_mes(int anio, int mes);
int fecha_valida(Fecha f);
Fecha fecha_actual(void);
Fecha fecha_sumar_dias(Fecha f, int dias);
int fecha_comparar(Fecha a, Fecha b);
int dias_diferencia(Fecha desde, Fecha hasta);
void fecha_a_texto(Fecha f, char *destino, int tam);
int fecha_desde_texto(const char *texto, Fecha *destino);

#endif
