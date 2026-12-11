#ifndef MEMORIA_H
#define MEMORIA_H

#include <stddef.h>

/* Envoltorios de memoria para detectar fallos y contar bloques en pruebas. */
void *mem_reservar(size_t bytes);
void *mem_redimensionar(void *bloque, size_t bytes);
void mem_liberar(void *bloque);
char *duplicar_texto(const char *texto);
long mem_bloques_activos(void);

#endif
