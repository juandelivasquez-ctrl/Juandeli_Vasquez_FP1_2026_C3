#include "memoria.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef DEBUG_MEM
static long bloques = 0;

long mem_bloques_activos(void)
{
    return bloques;
}
#else
long mem_bloques_activos(void)
{
    return 0;
}
#endif

void *mem_reservar(size_t bytes)
{
    void *p = malloc(bytes == 0 ? 1 : bytes);

    if (p == NULL) {
        fprintf(stderr, "Error: no hay memoria suficiente.\n");
        return NULL;
    }
#ifdef DEBUG_MEM
    bloques++;
#endif
    return p;
}

void *mem_redimensionar(void *bloque, size_t bytes)
{
    void *p = realloc(bloque, bytes == 0 ? 1 : bytes);

    if (p == NULL) {
        fprintf(stderr, "Error: no hay memoria suficiente.\n");
        return NULL;
    }
#ifdef DEBUG_MEM
    if (bloque == NULL) {
        bloques++;
    }
#endif
    return p;
}

void mem_liberar(void *bloque)
{
    if (bloque != NULL) {
        free(bloque);
#ifdef DEBUG_MEM
        bloques--;
#endif
    }
}

char *duplicar_texto(const char *texto)
{
    size_t largo;
    char *copia;

    if (texto == NULL) {
        return NULL;
    }

    largo = strlen(texto) + 1;
    copia = (char *)mem_reservar(largo);
    if (copia != NULL) {
        memcpy(copia, texto, largo);
    }
    return copia;
}
