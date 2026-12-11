#include "libros.h"

#include "memoria.h"
#include "validacion.h"

#include <stdio.h>
#include <string.h>

static int libros_reservar(ListaLibros *lista)
{
    int nueva;
    Libro *temporal;

    if (lista->cantidad < lista->capacidad) {
        return 1;
    }

    nueva = lista->capacidad == 0 ? 4 : lista->capacidad * 2;
    if (nueva < lista->capacidad ||
        (size_t)nueva > (size_t)-1 / sizeof(Libro)) {
        return 0;
    }

    temporal = (Libro *)mem_redimensionar(lista->datos,
                                          (size_t)nueva * sizeof(Libro));
    if (temporal == NULL) {
        return 0;
    }

    lista->datos = temporal;
    lista->capacidad = nueva;
    return 1;
}

void libros_iniciar(ListaLibros *lista)
{
    lista->datos = NULL;
    lista->cantidad = 0;
    lista->capacidad = 0;
}

void libros_liberar(ListaLibros *lista)
{
    int i;

    for (i = 0; i < lista->cantidad; i++) {
        mem_liberar(lista->datos[i].isbn);
        mem_liberar(lista->datos[i].titulo);
        mem_liberar(lista->datos[i].autor);
    }
    mem_liberar(lista->datos);
    libros_iniciar(lista);
}

Libro *libros_buscar_isbn(ListaLibros *lista, const char *isbn)
{
    int indice = libros_indice_isbn(lista, isbn);

    if (indice < 0) {
        return NULL;
    }
    return &lista->datos[indice];
}

int libros_indice_isbn(const ListaLibros *lista, const char *isbn)
{
    int i;

    for (i = 0; i < lista->cantidad; i++) {
        if (textos_iguales(lista->datos[i].isbn, isbn)) {
            return i;
        }
    }
    return -1;
}

int libros_contar_activos(const Biblioteca *b, const char *isbn)
{
    int i;
    int activos = 0;

    for (i = 0; i < b->prestamos.cantidad; i++) {
        if (!b->prestamos.datos[i].devuelto &&
            textos_iguales(b->prestamos.datos[i].isbn, isbn)) {
            activos++;
        }
    }
    return activos;
}

int libros_agregar(Biblioteca *b, const char *isbn, const char *titulo,
                   const char *autor, int ejemplares, char *error, int tam)
{
    Libro *libro;

    if (!validar_isbn(isbn)) {
        snprintf(error, (size_t)tam, "ISBN invalido: use 10 o 13 digitos.");
        return 0;
    }
    if (!validar_texto(titulo, 1, MAX_TITULO, "Titulo", error, tam) ||
        !validar_texto(autor, 1, MAX_AUTOR, "Autor", error, tam)) {
        return 0;
    }
    if (ejemplares < 1 || ejemplares > 9999) {
        snprintf(error, (size_t)tam, "Ejemplares debe estar entre 1 y 9999.");
        return 0;
    }
    if (libros_indice_isbn(&b->libros, isbn) >= 0) {
        snprintf(error, (size_t)tam, "Ya existe un libro con ese ISBN.");
        return 0;
    }
    if (!libros_reservar(&b->libros)) {
        snprintf(error, (size_t)tam, "No hay memoria para agregar el libro.");
        return 0;
    }

    libro = &b->libros.datos[b->libros.cantidad];
    libro->isbn = duplicar_texto(isbn);
    libro->titulo = duplicar_texto(titulo);
    libro->autor = duplicar_texto(autor);
    if (libro->isbn == NULL || libro->titulo == NULL || libro->autor == NULL) {
        mem_liberar(libro->isbn);
        mem_liberar(libro->titulo);
        mem_liberar(libro->autor);
        snprintf(error, (size_t)tam, "No hay memoria para agregar el libro.");
        return 0;
    }

    libro->ejemplares = ejemplares;
    libro->disponibles = ejemplares;
    b->libros.cantidad++;
    return 1;
}

int libros_modificar(Biblioteca *b, int indice, const char *titulo,
                     const char *autor, int ejemplares, char *error, int tam)
{
    Libro *libro;
    char *nuevo_titulo;
    char *nuevo_autor;
    int activos;

    if (indice < 0 || indice >= b->libros.cantidad) {
        snprintf(error, (size_t)tam, "Libro no encontrado.");
        return 0;
    }
    if (!validar_texto(titulo, 1, MAX_TITULO, "Titulo", error, tam) ||
        !validar_texto(autor, 1, MAX_AUTOR, "Autor", error, tam)) {
        return 0;
    }

    libro = &b->libros.datos[indice];
    activos = libros_contar_activos(b, libro->isbn);
    if (ejemplares < activos) {
        snprintf(error, (size_t)tam,
                 "Hay %d ejemplar(es) prestado(s); no puede bajar de ese total.",
                 activos);
        return 0;
    }
    if (ejemplares < 1 || ejemplares > 9999) {
        snprintf(error, (size_t)tam, "Ejemplares debe estar entre 1 y 9999.");
        return 0;
    }

    nuevo_titulo = duplicar_texto(titulo);
    nuevo_autor = duplicar_texto(autor);
    if (nuevo_titulo == NULL || nuevo_autor == NULL) {
        mem_liberar(nuevo_titulo);
        mem_liberar(nuevo_autor);
        snprintf(error, (size_t)tam, "No hay memoria para modificar el libro.");
        return 0;
    }

    mem_liberar(libro->titulo);
    mem_liberar(libro->autor);
    libro->titulo = nuevo_titulo;
    libro->autor = nuevo_autor;
    libro->ejemplares = ejemplares;
    libro->disponibles = ejemplares - activos;
    return 1;
}

int libros_eliminar(Biblioteca *b, int indice, char *error, int tam)
{
    Libro *libro;
    int i;

    if (indice < 0 || indice >= b->libros.cantidad) {
        snprintf(error, (size_t)tam, "Libro no encontrado.");
        return 0;
    }

    libro = &b->libros.datos[indice];
    for (i = 0; i < b->prestamos.cantidad; i++) {
        Prestamo *p = &b->prestamos.datos[i];
        if (!p->devuelto && textos_iguales(p->isbn, libro->isbn)) {
            snprintf(error, (size_t)tam,
                     "No se puede eliminar: el prestamo %d sigue activo.", p->id);
            return 0;
        }
    }

    mem_liberar(libro->isbn);
    mem_liberar(libro->titulo);
    mem_liberar(libro->autor);
    if (indice + 1 < b->libros.cantidad) {
        memmove(&b->libros.datos[indice], &b->libros.datos[indice + 1],
                (size_t)(b->libros.cantidad - indice - 1) * sizeof(Libro));
    }
    b->libros.cantidad--;
    return 1;
}
