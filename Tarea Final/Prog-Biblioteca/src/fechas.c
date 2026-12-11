#include "fechas.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

int es_bisiesto(int anio)
{
    if (anio % 400 == 0) {
        return 1;
    }
    if (anio % 100 == 0) {
        return 0;
    }
    return anio % 4 == 0;
}

int dias_del_mes(int anio, int mes)
{
    static const int dias[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (mes < 1 || mes > 12) {
        return 0;
    }
    if (mes == 2 && es_bisiesto(anio)) {
        return 29;
    }
    return dias[mes - 1];
}

int fecha_valida(Fecha f)
{
    if (f.anio < 1 || f.anio > 9999 || f.mes < 1 || f.mes > 12) {
        return 0;
    }
    return f.dia >= 1 && f.dia <= dias_del_mes(f.anio, f.mes);
}

Fecha fecha_actual(void)
{
    time_t ahora = time(NULL);
    struct tm *local = localtime(&ahora);
    Fecha f;

    if (local == NULL) {
        f.anio = 2000;
        f.mes = 1;
        f.dia = 1;
        return f;
    }

    f.anio = local->tm_year + 1900;
    f.mes = local->tm_mon + 1;
    f.dia = local->tm_mday;
    return f;
}

Fecha fecha_sumar_dias(Fecha f, int dias)
{
    while (dias > 0) {
        f.dia++;
        if (f.dia > dias_del_mes(f.anio, f.mes)) {
            f.dia = 1;
            f.mes++;
            if (f.mes > 12) {
                f.mes = 1;
                f.anio++;
            }
        }
        dias--;
    }

    while (dias < 0) {
        f.dia--;
        if (f.dia < 1) {
            f.mes--;
            if (f.mes < 1) {
                f.mes = 12;
                f.anio--;
            }
            f.dia = dias_del_mes(f.anio, f.mes);
        }
        dias++;
    }

    return f;
}

int fecha_comparar(Fecha a, Fecha b)
{
    if (a.anio != b.anio) {
        return a.anio < b.anio ? -1 : 1;
    }
    if (a.mes != b.mes) {
        return a.mes < b.mes ? -1 : 1;
    }
    if (a.dia != b.dia) {
        return a.dia < b.dia ? -1 : 1;
    }
    return 0;
}

int dias_diferencia(Fecha desde, Fecha hasta)
{
    int dias = 0;
    int signo = 1;
    Fecha temporal;

    if (fecha_comparar(desde, hasta) > 0) {
        temporal = desde;
        desde = hasta;
        hasta = temporal;
        signo = -1;
    }

    while (fecha_comparar(desde, hasta) < 0) {
        desde = fecha_sumar_dias(desde, 1);
        dias++;
    }
    return dias * signo;
}

void fecha_a_texto(Fecha f, char *destino, int tam)
{
    if (tam <= 0) {
        return;
    }
    snprintf(destino, (size_t)tam, "%04d-%02d-%02d", f.anio, f.mes, f.dia);
}

int fecha_desde_texto(const char *texto, Fecha *destino)
{
    int i;

    if (texto == NULL || destino == NULL || strlen(texto) != 10) {
        return 0;
    }
    if (texto[4] != '-' || texto[7] != '-') {
        return 0;
    }

    for (i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            continue;
        }
        if (texto[i] < '0' || texto[i] > '9') {
            return 0;
        }
    }

    destino->anio = (texto[0] - '0') * 1000 + (texto[1] - '0') * 100 +
                    (texto[2] - '0') * 10 + (texto[3] - '0');
    destino->mes = (texto[5] - '0') * 10 + (texto[6] - '0');
    destino->dia = (texto[8] - '0') * 10 + (texto[9] - '0');

    return fecha_valida(*destino);
}
