#include "estudiantes.h"

#include "memoria.h"
#include "validacion.h"

#include <stdio.h>
#include <string.h>

static int estudiantes_reservar(ListaEstudiantes *lista)
{
    int nueva;
    Estudiante *temporal;

    if (lista->cantidad < lista->capacidad) {
        return 1;
    }

    nueva = lista->capacidad == 0 ? 4 : lista->capacidad * 2;
    if (nueva < lista->capacidad ||
        (size_t)nueva > (size_t)-1 / sizeof(Estudiante)) {
        return 0;
    }

    temporal = (Estudiante *)mem_redimensionar(
        lista->datos, (size_t)nueva * sizeof(Estudiante));
    if (temporal == NULL) {
        return 0;
    }

    lista->datos = temporal;
    lista->capacidad = nueva;
    return 1;
}

void estudiantes_iniciar(ListaEstudiantes *lista)
{
    lista->datos = NULL;
    lista->cantidad = 0;
    lista->capacidad = 0;
}

void estudiantes_liberar(ListaEstudiantes *lista)
{
    int i;

    for (i = 0; i < lista->cantidad; i++) {
        mem_liberar(lista->datos[i].matricula);
        mem_liberar(lista->datos[i].nombre);
        mem_liberar(lista->datos[i].carrera);
        mem_liberar(lista->datos[i].telefono);
    }
    mem_liberar(lista->datos);
    estudiantes_iniciar(lista);
}

Estudiante *estudiantes_buscar_matricula(ListaEstudiantes *lista,
                                         const char *matricula)
{
    int indice = estudiantes_indice_matricula(lista, matricula);

    if (indice < 0) {
        return NULL;
    }
    return &lista->datos[indice];
}

int estudiantes_indice_matricula(const ListaEstudiantes *lista,
                                 const char *matricula)
{
    int i;

    for (i = 0; i < lista->cantidad; i++) {
        if (textos_iguales(lista->datos[i].matricula, matricula)) {
            return i;
        }
    }
    return -1;
}

int estudiantes_contar_activos(const Biblioteca *b, const char *matricula)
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

int estudiantes_agregar(Biblioteca *b, const char *matricula, const char *nombre,
                        const char *carrera, const char *telefono,
                        char *error, int tam)
{
    Estudiante *estudiante;

    if (!validar_matricula(matricula)) {
        snprintf(error, (size_t)tam,
                 "Matricula invalida: use de 4 a 12 letras o digitos.");
        return 0;
    }
    if (!validar_texto(nombre, 1, MAX_NOMBRE, "Nombre", error, tam) ||
        !validar_texto(carrera, 1, MAX_CARRERA, "Carrera", error, tam)) {
        return 0;
    }
    if (!validar_telefono(telefono)) {
        snprintf(error, (size_t)tam,
                 "Telefono invalido: use de 7 a 15 digitos.");
        return 0;
    }
    if (estudiantes_indice_matricula(&b->estudiantes, matricula) >= 0) {
        snprintf(error, (size_t)tam, "Ya existe un estudiante con esa matricula.");
        return 0;
    }
    if (!estudiantes_reservar(&b->estudiantes)) {
        snprintf(error, (size_t)tam, "No hay memoria para agregar el estudiante.");
        return 0;
    }

    estudiante = &b->estudiantes.datos[b->estudiantes.cantidad];
    estudiante->matricula = duplicar_texto(matricula);
    estudiante->nombre = duplicar_texto(nombre);
    estudiante->carrera = duplicar_texto(carrera);
    estudiante->telefono = duplicar_texto(telefono);
    if (estudiante->matricula == NULL || estudiante->nombre == NULL ||
        estudiante->carrera == NULL || estudiante->telefono == NULL) {
        mem_liberar(estudiante->matricula);
        mem_liberar(estudiante->nombre);
        mem_liberar(estudiante->carrera);
        mem_liberar(estudiante->telefono);
        snprintf(error, (size_t)tam, "No hay memoria para agregar el estudiante.");
        return 0;
    }

    b->estudiantes.cantidad++;
    return 1;
}

int estudiantes_modificar(Biblioteca *b, int indice, const char *nombre,
                          const char *carrera, const char *telefono,
                          char *error, int tam)
{
    Estudiante *estudiante;
    char *nuevo_nombre;
    char *nueva_carrera;
    char *nuevo_telefono;

    if (indice < 0 || indice >= b->estudiantes.cantidad) {
        snprintf(error, (size_t)tam, "Estudiante no encontrado.");
        return 0;
    }
    if (!validar_texto(nombre, 1, MAX_NOMBRE, "Nombre", error, tam) ||
        !validar_texto(carrera, 1, MAX_CARRERA, "Carrera", error, tam)) {
        return 0;
    }
    if (!validar_telefono(telefono)) {
        snprintf(error, (size_t)tam,
                 "Telefono invalido: use de 7 a 15 digitos.");
        return 0;
    }

    nuevo_nombre = duplicar_texto(nombre);
    nueva_carrera = duplicar_texto(carrera);
    nuevo_telefono = duplicar_texto(telefono);
    if (nuevo_nombre == NULL || nueva_carrera == NULL || nuevo_telefono == NULL) {
        mem_liberar(nuevo_nombre);
        mem_liberar(nueva_carrera);
        mem_liberar(nuevo_telefono);
        snprintf(error, (size_t)tam, "No hay memoria para modificar el estudiante.");
        return 0;
    }

    estudiante = &b->estudiantes.datos[indice];
    mem_liberar(estudiante->nombre);
    mem_liberar(estudiante->carrera);
    mem_liberar(estudiante->telefono);
    estudiante->nombre = nuevo_nombre;
    estudiante->carrera = nueva_carrera;
    estudiante->telefono = nuevo_telefono;
    return 1;
}

int estudiantes_eliminar(Biblioteca *b, int indice, char *error, int tam)
{
    Estudiante *estudiante;
    int i;

    if (indice < 0 || indice >= b->estudiantes.cantidad) {
        snprintf(error, (size_t)tam, "Estudiante no encontrado.");
        return 0;
    }

    estudiante = &b->estudiantes.datos[indice];
    for (i = 0; i < b->prestamos.cantidad; i++) {
        Prestamo *p = &b->prestamos.datos[i];
        if (!p->devuelto &&
            textos_iguales(p->matricula, estudiante->matricula)) {
            snprintf(error, (size_t)tam,
                     "No se puede eliminar: el prestamo %d sigue activo.", p->id);
            return 0;
        }
    }

    mem_liberar(estudiante->matricula);
    mem_liberar(estudiante->nombre);
    mem_liberar(estudiante->carrera);
    mem_liberar(estudiante->telefono);
    if (indice + 1 < b->estudiantes.cantidad) {
        memmove(&b->estudiantes.datos[indice],
                &b->estudiantes.datos[indice + 1],
                (size_t)(b->estudiantes.cantidad - indice - 1) *
                    sizeof(Estudiante));
    }
    b->estudiantes.cantidad--;
    return 1;
}
