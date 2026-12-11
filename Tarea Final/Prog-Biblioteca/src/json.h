#ifndef JSON_H
#define JSON_H

#include "modelo.h"

#define RUTA_JSON "biblioteca.json"

#define JSON_ERROR 0
#define JSON_OK 1
#define JSON_NO_EXISTE 2

int json_cargar(Biblioteca *b, const char *ruta, char *error, int tam);
int json_guardar(const Biblioteca *b, const char *ruta, char *error, int tam);

#endif
