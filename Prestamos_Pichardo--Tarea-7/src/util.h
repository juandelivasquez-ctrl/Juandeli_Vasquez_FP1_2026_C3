#ifndef UTIL_H
#define UTIL_H

#include <stddef.h>

/* Lectura validada desde el teclado */
int util_leer_texto(char *dest, size_t tam, const char *mensaje);
int util_leer_entero(const char *mensaje, int minimo, int maximo);
double util_leer_real(const char *mensaje, double minimo, double maximo);

#endif
