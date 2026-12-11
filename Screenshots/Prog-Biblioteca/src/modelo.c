#include "modelo.h"

#include "empleados.h"
#include "estudiantes.h"
#include "libros.h"
#include "prestamos.h"

void biblioteca_iniciar(Biblioteca *b)
{
    libros_iniciar(&b->libros);
    estudiantes_iniciar(&b->estudiantes);
    empleados_iniciar(&b->empleados);
    prestamos_iniciar(&b->prestamos);
    b->siguiente_id = 1;
}

void biblioteca_liberar(Biblioteca *b)
{
    libros_liberar(&b->libros);
    estudiantes_liberar(&b->estudiantes);
    empleados_liberar(&b->empleados);
    prestamos_liberar(&b->prestamos);
    b->siguiente_id = 1;
}
