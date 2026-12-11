#include "validacion.h"

#include "modelo.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void recortar(char *texto)
{
    char *inicio = texto;
    char *fin;
    size_t largo;

    if (texto == NULL) {
        return;
    }

    while (*inicio == ' ' || *inicio == '\t' || *inicio == '\r' || *inicio == '\n') {
        inicio++;
    }

    fin = inicio + strlen(inicio);
    while (fin > inicio && (fin[-1] == ' ' || fin[-1] == '\t' ||
                            fin[-1] == '\r' || fin[-1] == '\n')) {
        fin--;
    }

    largo = (size_t)(fin - inicio);
    memmove(texto, inicio, largo);
    texto[largo] = '\0';
}

int es_vacio(const char *texto)
{
    if (texto == NULL) {
        return 1;
    }
    while (*texto != '\0') {
        if (*texto != ' ' && *texto != '\t' && *texto != '\r' && *texto != '\n') {
            return 0;
        }
        texto++;
    }
    return 1;
}

int validar_texto(const char *texto, int minimo, int maximo,
                  const char *nombre, char *error, int tam)
{
    const char *inicio;
    const char *fin;
    int largo;

    if (texto == NULL) {
        snprintf(error, (size_t)tam, "%s es obligatorio.", nombre);
        return 0;
    }

    inicio = texto;
    while (*inicio == ' ' || *inicio == '\t') {
        inicio++;
    }
    fin = inicio + strlen(inicio);
    while (fin > inicio && (fin[-1] == ' ' || fin[-1] == '\t')) {
        fin--;
    }

    largo = (int)(fin - inicio);
    if (largo < minimo) {
        snprintf(error, (size_t)tam, "%s es obligatorio.", nombre);
        return 0;
    }
    if (largo > maximo) {
        snprintf(error, (size_t)tam, "%s no puede superar %d caracteres.",
                 nombre, maximo);
        return 0;
    }
    return 1;
}

int validar_isbn(const char *isbn)
{
    size_t largo;
    size_t i;

    if (isbn == NULL) {
        return 0;
    }

    largo = strlen(isbn);
    if (largo != 10 && largo != 13) {
        return 0;
    }

    for (i = 0; i < largo; i++) {
        unsigned char c = (unsigned char)isbn[i];
        if (isdigit(c)) {
            continue;
        }
        if (largo == 10 && i == 9 && (c == 'X' || c == 'x')) {
            continue;
        }
        return 0;
    }
    return 1;
}

int validar_telefono(const char *telefono)
{
    int digitos = 0;
    size_t i = 0;

    if (telefono == NULL || telefono[0] == '\0') {
        return 0;
    }

    if (telefono[0] == '+') {
        i = 1;
    }

    for (; telefono[i] != '\0'; i++) {
        unsigned char c = (unsigned char)telefono[i];
        if (isdigit(c)) {
            digitos++;
        } else if (c != ' ' && c != '-' && c != '(' && c != ')') {
            return 0;
        }
    }

    return digitos >= 7 && digitos <= 15;
}

int validar_entero(const char *texto, int minimo, int maximo, int *salida)
{
    long valor;
    char *fin;
    size_t i;

    if (texto == NULL || texto[0] == '\0') {
        return 0;
    }

    for (i = 0; texto[i] != '\0'; i++) {
        if (!isdigit((unsigned char)texto[i])) {
            return 0;
        }
    }

    valor = strtol(texto, &fin, 10);
    if (*fin != '\0' || valor < minimo || valor > maximo) {
        return 0;
    }

    *salida = (int)valor;
    return 1;
}

int validar_matricula(const char *matricula)
{
    size_t largo;
    size_t i;

    if (matricula == NULL) {
        return 0;
    }
    largo = strlen(matricula);
    if (largo < 4 || largo > MAX_MATRICULA) {
        return 0;
    }
    for (i = 0; i < largo; i++) {
        if (!isalnum((unsigned char)matricula[i])) {
            return 0;
        }
    }
    return 1;
}

int validar_codigo(const char *codigo)
{
    size_t largo;
    size_t i;

    if (codigo == NULL) {
        return 0;
    }
    largo = strlen(codigo);
    if (largo < 2 || largo > MAX_CODIGO) {
        return 0;
    }
    for (i = 0; i < largo; i++) {
        if (!isalnum((unsigned char)codigo[i])) {
            return 0;
        }
    }
    return 1;
}

int textos_iguales(const char *a, const char *b)
{
    if (a == NULL || b == NULL) {
        return a == b;
    }
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

int texto_contiene(const char *texto, const char *busqueda)
{
    size_t i;
    size_t j;
    size_t largo_texto;
    size_t largo_busqueda;

    if (texto == NULL || busqueda == NULL) {
        return 0;
    }
    if (busqueda[0] == '\0') {
        return 1;
    }

    largo_texto = strlen(texto);
    largo_busqueda = strlen(busqueda);
    if (largo_busqueda > largo_texto) {
        return 0;
    }

    for (i = 0; i + largo_busqueda <= largo_texto; i++) {
        for (j = 0; j < largo_busqueda; j++) {
            if (tolower((unsigned char)texto[i + j]) !=
                tolower((unsigned char)busqueda[j])) {
                break;
            }
        }
        if (j == largo_busqueda) {
            return 1;
        }
    }
    return 0;
}
