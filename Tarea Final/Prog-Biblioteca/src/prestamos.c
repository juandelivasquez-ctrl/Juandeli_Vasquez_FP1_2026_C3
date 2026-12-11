#include "prestamos.h"

#include "empleados.h"
#include "estudiantes.h"
#include "fechas.h"
#include "libros.h"
#include "memoria.h"
#include "validacion.h"

#include <limits.h>
#include <stdio.h>
#include <string.h>

#define DIAS_PRESTAMO 7

static int prestamos_reservar(ListaPrestamos *lista)
{
    int nueva;
    Prestamo *temporal;

    if (lista->cantidad < lista->capacidad) {
        return 1;
    }

    nueva = lista->capacidad == 0 ? 4 : lista->capacidad * 2;
    if (nueva < lista->capacidad ||
        (size_t)nueva > (size_t)-1 / sizeof(Prestamo)) {
        return 0;
    }

    temporal = (Prestamo *)mem_redimensionar(
        lista->datos, (size_t)nueva * sizeof(Prestamo));
    if (temporal == NULL) {
        return 0;
    }

    lista->datos = temporal;
    lista->capacidad = nueva;
    return 1;
}

void prestamos_iniciar(ListaPrestamos *lista)
{
    lista->datos = NULL;
    lista->cantidad = 0;
    lista->capacidad = 0;
}

void prestamos_liberar(ListaPrestamos *lista)
{
    int i;

    for (i = 0; i < lista->cantidad; i++) {
        mem_liberar(lista->datos[i].matricula);
        mem_liberar(lista->datos[i].isbn);
        mem_liberar(lista->datos[i].codigo_empleado);
    }
    mem_liberar(lista->datos);
    prestamos_iniciar(lista);
}

Prestamo *prestamos_buscar_id(ListaPrestamos *lista, int id)
{
    int i;

    for (i = 0; i < lista->cantidad; i++) {
        if (lista->datos[i].id == id) {
            return &lista->datos[i];
        }
    }
    return NULL;
}

const char *prestamo_estado(const Prestamo *p, Fecha hoy)
{
    if (p->devuelto) {
        return "Devuelto";
    }
    if (fecha_comparar(hoy, p->limite) > 0) {
        return "Vencido";
    }
    return "Activo";
}

int prestamos_contar_activos_por_isbn(const Biblioteca *b, const char *isbn)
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

int prestamos_contar_activos_por_matricula(const Biblioteca *b,
                                           const char *matricula)
{
    int i;
    int activos = 0;

    for (i = 0; i < b->prestamos.cantidad; i++) {
        if (!b->prestamos.datos[i].devuelto &&
            textos_iguales(b->prestamos.datos[i].matricula, matricula)) {
            activos++;
        }
    }
    return activos;
}

int prestamos_contar_activos_por_empleado(const Biblioteca *b,
                                          const char *codigo)
{
    int i;
    int activos = 0;

    for (i = 0; i < b->prestamos.cantidad; i++) {
        if (!b->prestamos.datos[i].devuelto &&
            textos_iguales(b->prestamos.datos[i].codigo_empleado, codigo)) {
            activos++;
        }
    }
    return activos;
}

int prestamos_insertar(Biblioteca *b, int id, const char *matricula,
                       const char *isbn, const char *codigo,
                       Fecha prestamo, Fecha limite, Fecha devolucion,
                       int devuelto, char *error, int tam)
{
    Prestamo *p;

    if (id <= 0) {
        snprintf(error, (size_t)tam, "El identificador debe ser positivo.");
        return 0;
    }
    if (prestamos_buscar_id(&b->prestamos, id) != NULL) {
        snprintf(error, (size_t)tam, "El identificador %d esta repetido.", id);
        return 0;
    }
    if (!validar_matricula(matricula) || !validar_isbn(isbn) ||
        !validar_codigo(codigo)) {
        snprintf(error, (size_t)tam, "Prestamo con claves invalidas.");
        return 0;
    }
    if (!fecha_valida(prestamo) || !fecha_valida(limite)) {
        snprintf(error, (size_t)tam, "Prestamo con fechas invalidas.");
        return 0;
    }
    if (fecha_comparar(fecha_sumar_dias(prestamo, DIAS_PRESTAMO), limite) != 0) {
        snprintf(error, (size_t)tam, "La fecha limite no corresponde a 7 dias.");
        return 0;
    }
    if (devuelto) {
        if (!fecha_valida(devolucion) ||
            fecha_comparar(devolucion, prestamo) < 0) {
            snprintf(error, (size_t)tam, "Fecha de devolucion invalida.");
            return 0;
        }
    }

    if (!prestamos_reservar(&b->prestamos)) {
        snprintf(error, (size_t)tam, "No hay memoria para agregar el prestamo.");
        return 0;
    }

    p = &b->prestamos.datos[b->prestamos.cantidad];
    p->matricula = duplicar_texto(matricula);
    p->isbn = duplicar_texto(isbn);
    p->codigo_empleado = duplicar_texto(codigo);
    if (p->matricula == NULL || p->isbn == NULL || p->codigo_empleado == NULL) {
        mem_liberar(p->matricula);
        mem_liberar(p->isbn);
        mem_liberar(p->codigo_empleado);
        snprintf(error, (size_t)tam, "No hay memoria para agregar el prestamo.");
        return 0;
    }

    p->id = id;
    p->prestamo = prestamo;
    p->limite = limite;
    p->devolucion = devolucion;
    p->devuelto = devuelto ? 1 : 0;
    b->prestamos.cantidad++;
    return 1;
}

int prestamos_crear(Biblioteca *b, const char *matricula, const char *isbn,
                    const char *codigo, char *error, int tam)
{
    Fecha hoy;
    Fecha limite;
    Fecha vacia = {0, 0, 0};
    int indice_libro;
    int indice_estudiante;
    int indice_empleado;
    int i;
    int id;

    indice_estudiante = estudiantes_indice_matricula(&b->estudiantes, matricula);
    if (indice_estudiante < 0) {
        snprintf(error, (size_t)tam, "No existe un estudiante con esa matricula.");
        return 0;
    }

    indice_libro = libros_indice_isbn(&b->libros, isbn);
    if (indice_libro < 0) {
        snprintf(error, (size_t)tam, "No existe un libro con ese ISBN.");
        return 0;
    }

    indice_empleado = empleados_indice_codigo(&b->empleados, codigo);
    if (indice_empleado < 0) {
        snprintf(error, (size_t)tam, "No existe un empleado con ese codigo.");
        return 0;
    }

    if (b->libros.datos[indice_libro].disponibles <= 0) {
        snprintf(error, (size_t)tam, "No hay ejemplares disponibles de ese libro.");
        return 0;
    }

    hoy = fecha_actual();
    for (i = 0; i < b->prestamos.cantidad; i++) {
        Prestamo *p = &b->prestamos.datos[i];
        if (!p->devuelto &&
            textos_iguales(p->matricula, matricula) &&
            fecha_comparar(hoy, p->limite) > 0) {
            snprintf(error, (size_t)tam,
                     "El estudiante tiene el prestamo %d vencido sin devolver.",
                     p->id);
            return 0;
        }
    }

    if (b->siguiente_id <= 0 || b->siguiente_id == INT_MAX) {
        snprintf(error, (size_t)tam, "No se pudo asignar un identificador.");
        return 0;
    }

    id = b->siguiente_id;
    limite = fecha_sumar_dias(hoy, DIAS_PRESTAMO);

    if (!prestamos_insertar(b, id, matricula, isbn, codigo, hoy, limite,
                            vacia, 0, error, tam)) {
        return 0;
    }

    b->siguiente_id++;
    b->libros.datos[indice_libro].disponibles--;
    return 1;
}

int prestamos_devolver(Biblioteca *b, int id, char *mensaje, int tam)
{
    Prestamo *p;
    Libro *libro;
    Fecha hoy;
    int atraso;

    p = prestamos_buscar_id(&b->prestamos, id);
    if (p == NULL) {
        snprintf(mensaje, (size_t)tam, "No existe el prestamo %d.", id);
        return 0;
    }
    if (p->devuelto) {
        snprintf(mensaje, (size_t)tam, "El prestamo %d ya fue devuelto.", id);
        return 0;
    }

    hoy = fecha_actual();
    p->devolucion = hoy;
    p->devuelto = 1;

    libro = libros_buscar_isbn(&b->libros, p->isbn);
    if (libro != NULL && libro->disponibles < libro->ejemplares) {
        libro->disponibles++;
    }

    atraso = dias_diferencia(p->limite, hoy);
    if (atraso > 0) {
        snprintf(mensaje, (size_t)tam,
                 "Devolucion registrada. Atraso: %d dia(s).", atraso);
    } else {
        snprintf(mensaje, (size_t)tam, "Devolucion registrada a tiempo.");
    }
    return 1;
}
