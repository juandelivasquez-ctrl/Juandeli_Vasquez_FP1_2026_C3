#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

#define TAM_BUFFER 1024

/*
 * Lee una linea y quita el salto de linea.
 * Devuelve 1 si la linea cupo completa y 0 si era demasiado larga.
 */
static int leer_linea(char *dest, size_t tam, const char *mensaje)
{
    char temp[TAM_BUFFER];
    size_t lon;
    int c;
    int completo = 1;

    printf("%s", mensaje);
    if (fgets(temp, sizeof temp, stdin) == NULL) {
        printf("Error: no se pudo leer la entrada.\n");
        exit(EXIT_FAILURE);
    }

    lon = strlen(temp);
    if (lon > 0 && temp[lon - 1] == '\n') {
        temp[lon - 1] = '\0';
    } else {
        while ((c = getchar()) != '\n' && c != EOF) { }
        completo = 0;
    }

    if (strlen(temp) >= tam) {
        temp[tam - 1] = '\0';
        completo = 0;
    }

    strcpy(dest, temp);
    if (!completo) {
        printf("Error: linea demasiado larga (maximo %lu caracteres).\n",
               (unsigned long)(tam - 1));
    }
    return completo;
}

/* Quita comillas y barras invertidas para no romper el JSON. */
static void sanear(char *texto)
{
    size_t i;
    for (i = 0; texto[i] != '\0'; i++) {
        if (texto[i] == '"' || texto[i] == '\\') {
            texto[i] = ' ';
        }
    }
}

int util_leer_texto(char *dest, size_t tam, const char *mensaje)
{
    char temp[TAM_BUFFER];

    if (tam > sizeof temp) {
        tam = sizeof temp;
    }
    if (!leer_linea(temp, tam, mensaje)) {
        return 0;
    }
    if (temp[0] == '\0') {
        printf("Error: el texto no puede estar vacio.\n");
        return 0;
    }
    sanear(temp);
    strcpy(dest, temp);
    return 1;
}

int util_leer_entero(const char *mensaje, int minimo, int maximo)
{
    char linea[TAM_BUFFER];
    char *fin;
    long valor;

    for (;;) {
        if (!leer_linea(linea, sizeof linea, mensaje)) {
            continue;
        }
        errno = 0;
        valor = strtol(linea, &fin, 10);
        while (isspace((unsigned char)*fin)) {
            fin++;
        }
        if (errno == 0 && fin != linea && *fin == '\0' &&
            valor >= (long)minimo && valor <= (long)maximo) {
            return (int)valor;
        }
        printf("Error: ingrese un entero entre %d y %d.\n", minimo, maximo);
    }
}

double util_leer_real(const char *mensaje, double minimo, double maximo)
{
    char linea[TAM_BUFFER];
    char *fin;
    double valor;

    for (;;) {
        if (!leer_linea(linea, sizeof linea, mensaje)) {
            continue;
        }
        errno = 0;
        valor = strtod(linea, &fin);
        while (isspace((unsigned char)*fin)) {
            fin++;
        }
        if (errno == 0 && fin != linea && *fin == '\0' &&
            valor >= minimo && valor <= maximo) {
            return valor;
        }
        printf("Error: ingrese un numero entre %.2f y %.2f.\n", minimo, maximo);
    }
}
