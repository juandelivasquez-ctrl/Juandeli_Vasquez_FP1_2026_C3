#ifndef LIBROS_H
#define LIBROS_H

#include "modelo.h"

void libros_iniciar(ListaLibros *lista);
void libros_liberar(ListaLibros *lista);
int libros_agregar(Biblioteca *b, const char *isbn, const char *titulo,
                   const char *autor, int ejemplares, char *error, int tam);
int libros_modificar(Biblioteca *b, int indice, const char *titulo,
                     const char *autor, int ejemplares, char *error, int tam);
int libros_eliminar(Biblioteca *b, int indice, char *error, int tam);
Libro *libros_buscar_isbn(ListaLibros *lista, const char *isbn);
int libros_indice_isbn(const ListaLibros *lista, const char *isbn);
int libros_contar_activos(const Biblioteca *b, const char *isbn);

#endif
