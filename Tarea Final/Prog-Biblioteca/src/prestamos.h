#ifndef PRESTAMOS_H
#define PRESTAMOS_H

#include "modelo.h"

void prestamos_iniciar(ListaPrestamos *lista);
void prestamos_liberar(ListaPrestamos *lista);
int prestamos_insertar(Biblioteca *b, int id, const char *matricula,
                       const char *isbn, const char *codigo,
                       Fecha prestamo, Fecha limite, Fecha devolucion,
                       int devuelto, char *error, int tam);
int prestamos_crear(Biblioteca *b, const char *matricula, const char *isbn,
                    const char *codigo, char *error, int tam);
int prestamos_devolver(Biblioteca *b, int id, char *mensaje, int tam);
Prestamo *prestamos_buscar_id(ListaPrestamos *lista, int id);
const char *prestamo_estado(const Prestamo *p, Fecha hoy);
int prestamos_contar_activos_por_isbn(const Biblioteca *b, const char *isbn);
int prestamos_contar_activos_por_matricula(const Biblioteca *b,
                                           const char *matricula);
int prestamos_contar_activos_por_empleado(const Biblioteca *b,
                                          const char *codigo);

#endif
