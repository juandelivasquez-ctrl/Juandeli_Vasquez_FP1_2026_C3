#include "empleados.h"

#include "memoria.h"
#include "validacion.h"

#include <stdio.h>
#include <string.h>

static int empleados_reservar(ListaEmpleados *lista)
{
    int nueva;
    Empleado *temporal;

    if (lista->cantidad < lista->capacidad) {
        return 1;
    }

    nueva = lista->capacidad == 0 ? 4 : lista->capacidad * 2;
    if (nueva < lista->capacidad ||
        (size_t)nueva > (size_t)-1 / sizeof(Empleado)) {
        return 0;
    }

    temporal = (Empleado *)mem_redimensionar(
        lista->datos, (size_t)nueva * sizeof(Empleado));
    if (temporal == NULL) {
        return 0;
    }

    lista->datos = temporal;
    lista->capacidad = nueva;
    return 1;
}

void empleados_iniciar(ListaEmpleados *lista)
{
    lista->datos = NULL;
    lista->cantidad = 0;
    lista->capacidad = 0;
}

void empleados_liberar(ListaEmpleados *lista)
{
    int i;

    for (i = 0; i < lista->cantidad; i++) {
        mem_liberar(lista->datos[i].codigo);
        mem_liberar(lista->datos[i].nombre);
        mem_liberar(lista->datos[i].cargo);
        mem_liberar(lista->datos[i].telefono);
    }
    mem_liberar(lista->datos);
    empleados_iniciar(lista);
}

Empleado *empleados_buscar_codigo(ListaEmpleados *lista, const char *codigo)
{
    int indice = empleados_indice_codigo(lista, codigo);

    if (indice < 0) {
        return NULL;
    }
    return &lista->datos[indice];
}

int empleados_indice_codigo(const ListaEmpleados *lista, const char *codigo)
{
    int i;

    for (i = 0; i < lista->cantidad; i++) {
        if (textos_iguales(lista->datos[i].codigo, codigo)) {
            return i;
        }
    }
    return -1;
}

int empleados_contar_activos(const Biblioteca *b, const char *codigo)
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

int empleados_agregar(Biblioteca *b, const char *codigo, const char *nombre,
                      const char *cargo, const char *telefono,
                      char *error, int tam)
{
    Empleado *empleado;

    if (!validar_codigo(codigo)) {
        snprintf(error, (size_t)tam,
                 "Codigo invalido: use de 2 a 12 letras o digitos.");
        return 0;
    }
    if (!validar_texto(nombre, 1, MAX_NOMBRE, "Nombre", error, tam) ||
        !validar_texto(cargo, 1, MAX_CARGO, "Cargo", error, tam)) {
        return 0;
    }
    if (!validar_telefono(telefono)) {
        snprintf(error, (size_t)tam,
                 "Telefono invalido: use de 7 a 15 digitos.");
        return 0;
    }
    if (empleados_indice_codigo(&b->empleados, codigo) >= 0) {
        snprintf(error, (size_t)tam, "Ya existe un empleado con ese codigo.");
        return 0;
    }
    if (!empleados_reservar(&b->empleados)) {
        snprintf(error, (size_t)tam, "No hay memoria para agregar el empleado.");
        return 0;
    }

    empleado = &b->empleados.datos[b->empleados.cantidad];
    empleado->codigo = duplicar_texto(codigo);
    empleado->nombre = duplicar_texto(nombre);
    empleado->cargo = duplicar_texto(cargo);
    empleado->telefono = duplicar_texto(telefono);
    if (empleado->codigo == NULL || empleado->nombre == NULL ||
        empleado->cargo == NULL || empleado->telefono == NULL) {
        mem_liberar(empleado->codigo);
        mem_liberar(empleado->nombre);
        mem_liberar(empleado->cargo);
        mem_liberar(empleado->telefono);
        snprintf(error, (size_t)tam, "No hay memoria para agregar el empleado.");
        return 0;
    }

    b->empleados.cantidad++;
    return 1;
}

int empleados_modificar(Biblioteca *b, int indice, const char *nombre,
                        const char *cargo, const char *telefono,
                        char *error, int tam)
{
    Empleado *empleado;
    char *nuevo_nombre;
    char *nuevo_cargo;
    char *nuevo_telefono;

    if (indice < 0 || indice >= b->empleados.cantidad) {
        snprintf(error, (size_t)tam, "Empleado no encontrado.");
        return 0;
    }
    if (!validar_texto(nombre, 1, MAX_NOMBRE, "Nombre", error, tam) ||
        !validar_texto(cargo, 1, MAX_CARGO, "Cargo", error, tam)) {
        return 0;
    }
    if (!validar_telefono(telefono)) {
        snprintf(error, (size_t)tam,
                 "Telefono invalido: use de 7 a 15 digitos.");
        return 0;
    }

    nuevo_nombre = duplicar_texto(nombre);
    nuevo_cargo = duplicar_texto(cargo);
    nuevo_telefono = duplicar_texto(telefono);
    if (nuevo_nombre == NULL || nuevo_cargo == NULL || nuevo_telefono == NULL) {
        mem_liberar(nuevo_nombre);
        mem_liberar(nuevo_cargo);
        mem_liberar(nuevo_telefono);
        snprintf(error, (size_t)tam, "No hay memoria para modificar el empleado.");
        return 0;
    }

    empleado = &b->empleados.datos[indice];
    mem_liberar(empleado->nombre);
    mem_liberar(empleado->cargo);
    mem_liberar(empleado->telefono);
    empleado->nombre = nuevo_nombre;
    empleado->cargo = nuevo_cargo;
    empleado->telefono = nuevo_telefono;
    return 1;
}

int empleados_eliminar(Biblioteca *b, int indice, char *error, int tam)
{
    Empleado *empleado;
    int i;

    if (indice < 0 || indice >= b->empleados.cantidad) {
        snprintf(error, (size_t)tam, "Empleado no encontrado.");
        return 0;
    }

    empleado = &b->empleados.datos[indice];
    for (i = 0; i < b->prestamos.cantidad; i++) {
        Prestamo *p = &b->prestamos.datos[i];
        if (!p->devuelto &&
            textos_iguales(p->codigo_empleado, empleado->codigo)) {
            snprintf(error, (size_t)tam,
                     "No se puede eliminar: el prestamo %d sigue activo.", p->id);
            return 0;
        }
    }

    mem_liberar(empleado->codigo);
    mem_liberar(empleado->nombre);
    mem_liberar(empleado->cargo);
    mem_liberar(empleado->telefono);
    if (indice + 1 < b->empleados.cantidad) {
        memmove(&b->empleados.datos[indice], &b->empleados.datos[indice + 1],
                (size_t)(b->empleados.cantidad - indice - 1) *
                    sizeof(Empleado));
    }
    b->empleados.cantidad--;
    return 1;
}
