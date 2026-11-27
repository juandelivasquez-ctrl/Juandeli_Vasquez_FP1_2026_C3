#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "datos.h"
#include "prestamos.h"

Cliente clientes[MAX_CLIENTES];
int num_clientes = 0;
Prestamo prestamos[MAX_PRESTAMOS];
int num_prestamos = 0;

/* ---------------- lectura del JSON con codigo propio ---------------- */

static void saltar(const char **p)
{
    while (**p == ' ' || **p == '\n' || **p == '\r' || **p == '\t') {
        (*p)++;
    }
}

static void leer_cadena(const char **p, char *dest, size_t tam)
{
    size_t i = 0;

    saltar(p);
    if (**p == '"') {
        (*p)++;
        while (**p != '\0' && **p != '"') {
            if (i + 1 < tam) {
                dest[i++] = **p;
            }
            (*p)++;
        }
        if (**p == '"') {
            (*p)++;
        }
    }
    dest[i] = '\0';
}

static int leer_numero(const char **p, double *dest)
{
    char *fin;

    saltar(p);
    errno = 0;
    *dest = strtod(*p, &fin);
    if (fin == *p || errno == ERANGE) {
        return 0;
    }
    *p = fin;
    return 1;
}

static void parsear_pagos(const char **p, Prestamo *pr)
{
    Pago pago;
    char clave[MAX_TEXTO];
    double num;

    saltar(p);
    if (**p != '[') {
        return;
    }
    (*p)++;
    for (;;) {
        memset(&pago, 0, sizeof pago);
        saltar(p);
        if (**p == ']') {
            (*p)++;
            break;
        }
        if (**p != '{') {
            break;
        }
        (*p)++;
        for (;;) {
            saltar(p);
            if (**p == '}') {
                (*p)++;
                break;
            }
            leer_cadena(p, clave, sizeof clave);
            saltar(p);
            if (**p == ':') {
                (*p)++;
            }
            if (strcmp(clave, "mes") == 0) {
                if (leer_numero(p, &num)) {
                    pago.mes = (int)num;
                }
            } else if (strcmp(clave, "monto") == 0) {
                leer_numero(p, &pago.monto);
            } else if (strcmp(clave, "saldo") == 0) {
                leer_numero(p, &pago.saldo);
            }
            saltar(p);
            if (**p == ',') {
                (*p)++;
                continue;
            }
            if (**p == '}') {
                (*p)++;
                break;
            }
            break;
        }
        if (pr->num_pagos < MAX_PAGOS) {
            pr->pagos[pr->num_pagos++] = pago;
        }
        saltar(p);
        if (**p == ',') {
            (*p)++;
            continue;
        }
        if (**p == ']') {
            (*p)++;
            break;
        }
        break;
    }
}

static void parsear_cliente(const char **p, Cliente *c)
{
    char clave[MAX_TEXTO];
    double num;

    memset(c, 0, sizeof *c);
    saltar(p);
    if (**p != '{') {
        return;
    }
    (*p)++;
    for (;;) {
        saltar(p);
        if (**p == '}') {
            (*p)++;
            break;
        }
        leer_cadena(p, clave, sizeof clave);
        saltar(p);
        if (**p == ':') {
            (*p)++;
        }
        if (strcmp(clave, "id") == 0) {
            if (leer_numero(p, &num)) {
                c->id = (int)num;
            }
        } else if (strcmp(clave, "nombre") == 0) {
            leer_cadena(p, c->nombre, sizeof c->nombre);
        } else if (strcmp(clave, "borrado") == 0) {
            if (leer_numero(p, &num)) {
                c->borrado = (int)num;
            }
        }
        saltar(p);
        if (**p == ',') {
            (*p)++;
            continue;
        }
        if (**p == '}') {
            (*p)++;
            break;
        }
        break;
    }
}

static void parsear_prestamo(const char **p, Prestamo *pr)
{
    char clave[MAX_TEXTO];
    double num;

    memset(pr, 0, sizeof *pr);
    saltar(p);
    if (**p != '{') {
        return;
    }
    (*p)++;
    for (;;) {
        saltar(p);
        if (**p == '}') {
            (*p)++;
            break;
        }
        leer_cadena(p, clave, sizeof clave);
        saltar(p);
        if (**p == ':') {
            (*p)++;
        }
        if (strcmp(clave, "id") == 0) {
            if (leer_numero(p, &num)) {
                pr->id = (int)num;
            }
        } else if (strcmp(clave, "cliente_id") == 0) {
            if (leer_numero(p, &num)) {
                pr->cliente_id = (int)num;
            }
        } else if (strcmp(clave, "vehiculo") == 0) {
            leer_cadena(p, pr->vehiculo, sizeof pr->vehiculo);
        } else if (strcmp(clave, "valor") == 0) {
            leer_numero(p, &pr->valor);
        } else if (strcmp(clave, "avance") == 0) {
            leer_numero(p, &pr->avance);
        } else if (strcmp(clave, "meses") == 0) {
            if (leer_numero(p, &num)) {
                pr->meses = (int)num;
            }
        } else if (strcmp(clave, "tasa_anual") == 0) {
            leer_numero(p, &pr->tasa_anual);
        } else if (strcmp(clave, "cuota") == 0) {
            leer_numero(p, &pr->cuota);
        } else if (strcmp(clave, "pagos") == 0) {
            parsear_pagos(p, pr);
        }
        saltar(p);
        if (**p == ',') {
            (*p)++;
            continue;
        }
        if (**p == '}') {
            (*p)++;
            break;
        }
        break;
    }
    /* Se recalcula para no depender del redondeo guardado en el archivo. */
    pr->cuota = prestamos_calcular_cuota(pr->valor, pr->avance,
                                         pr->meses, pr->tasa_anual);
}

static void parsear_lista_clientes(const char **p)
{
    Cliente c;

    saltar(p);
    if (**p != '[') {
        return;
    }
    (*p)++;
    for (;;) {
        saltar(p);
        if (**p == ']') {
            (*p)++;
            break;
        }
        parsear_cliente(p, &c);
        if (num_clientes < MAX_CLIENTES) {
            clientes[num_clientes++] = c;
        }
        saltar(p);
        if (**p == ',') {
            (*p)++;
            continue;
        }
        if (**p == ']') {
            (*p)++;
            break;
        }
        break;
    }
}

static void parsear_lista_prestamos(const char **p)
{
    Prestamo pr;

    saltar(p);
    if (**p != '[') {
        return;
    }
    (*p)++;
    for (;;) {
        saltar(p);
        if (**p == ']') {
            (*p)++;
            break;
        }
        parsear_prestamo(p, &pr);
        if (num_prestamos < MAX_PRESTAMOS) {
            prestamos[num_prestamos++] = pr;
        }
        saltar(p);
        if (**p == ',') {
            (*p)++;
            continue;
        }
        if (**p == ']') {
            (*p)++;
            break;
        }
        break;
    }
}

void datos_cargar(void)
{
    FILE *f;
    char *buffer;
    long tam;
    const char *p;
    char clave[MAX_TEXTO];

    num_clientes = 0;
    num_prestamos = 0;

    /* modo binario: asi ftell y fread cuentan los mismos bytes en Windows */
    f = fopen(ARCHIVO_DATOS, "rb");
    if (f == NULL) {
        return;   /* primera ejecucion: no hay archivo todavia */
    }

    fseek(f, 0, SEEK_END);
    tam = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (tam < 0) {
        fclose(f);
        return;
    }

    buffer = malloc((size_t)tam + 1);
    if (buffer == NULL) {
        fclose(f);
        return;
    }
    if (fread(buffer, 1, (size_t)tam, f) != (size_t)tam) {
        free(buffer);
        fclose(f);
        return;
    }
    buffer[tam] = '\0';
    fclose(f);

    p = buffer;
    saltar(&p);
    if (*p == '{') {
        p++;
        for (;;) {
            saltar(&p);
            if (*p == '}') {
                p++;
                break;
            }
            leer_cadena(&p, clave, sizeof clave);
            saltar(&p);
            if (*p == ':') {
                p++;
            }
            if (strcmp(clave, "clientes") == 0) {
                parsear_lista_clientes(&p);
            } else if (strcmp(clave, "prestamos") == 0) {
                parsear_lista_prestamos(&p);
            }
            saltar(&p);
            if (*p == ',') {
                p++;
                continue;
            }
            if (*p == '}') {
                p++;
                break;
            }
            break;
        }
    }
    free(buffer);
}

/* ---------------- escritura del JSON ---------------- */

void datos_guardar(void)
{
    FILE *f;
    int i;
    int j;

    f = fopen(ARCHIVO_DATOS, "wb");
    if (f == NULL) {
        printf("Error: no se pudo abrir %s para escribir.\n", ARCHIVO_DATOS);
        return;
    }

    fprintf(f, "{\n  \"clientes\": [\n");
    for (i = 0; i < num_clientes; i++) {
        fprintf(f, "    {\"id\": %d, \"nombre\": \"%s\", \"borrado\": %d}%s\n",
                clientes[i].id, clientes[i].nombre, clientes[i].borrado,
                (i + 1 < num_clientes) ? "," : "");
    }
    fprintf(f, "  ],\n  \"prestamos\": [\n");
    for (i = 0; i < num_prestamos; i++) {
        Prestamo *pr = &prestamos[i];
        fprintf(f, "    {\"id\": %d, \"cliente_id\": %d, \"vehiculo\": \"%s\", "
                   "\"valor\": %.2f, \"avance\": %.2f, \"meses\": %d, "
                   "\"tasa_anual\": %.2f, \"cuota\": %.6f, \"pagos\": [",
                pr->id, pr->cliente_id, pr->vehiculo, pr->valor, pr->avance,
                pr->meses, pr->tasa_anual, pr->cuota);
        for (j = 0; j < pr->num_pagos; j++) {
            fprintf(f, "{\"mes\": %d, \"monto\": %.2f, \"saldo\": %.2f}%s",
                    pr->pagos[j].mes, pr->pagos[j].monto, pr->pagos[j].saldo,
                    (j + 1 < pr->num_pagos) ? ", " : "");
        }
        fprintf(f, "]}%s\n", (i + 1 < num_prestamos) ? "," : "");
    }
    fprintf(f, "  ]\n}\n");
    fclose(f);
}

/* ---------------- utilidades ---------------- */

int datos_nuevo_id_cliente(void)
{
    int i;
    int max = 0;

    for (i = 0; i < num_clientes; i++) {
        if (clientes[i].id > max) {
            max = clientes[i].id;
        }
    }
    return max + 1;
}

int datos_nuevo_id_prestamo(void)
{
    int i;
    int max = 0;

    for (i = 0; i < num_prestamos; i++) {
        if (prestamos[i].id > max) {
            max = prestamos[i].id;
        }
    }
    return max + 1;
}

Cliente *datos_buscar_cliente(int id)
{
    int i;

    for (i = 0; i < num_clientes; i++) {
        if (clientes[i].id == id) {
            return &clientes[i];
        }
    }
    return NULL;
}

Prestamo *datos_buscar_prestamo(int id)
{
    int i;

    for (i = 0; i < num_prestamos; i++) {
        if (prestamos[i].id == id) {
            return &prestamos[i];
        }
    }
    return NULL;
}
