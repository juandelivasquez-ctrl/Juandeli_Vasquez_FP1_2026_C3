#ifndef EMPLEADOS_H
#define EMPLEADOS_H

#include "modelo.h"

void empleados_iniciar(ListaEmpleados *lista);
void empleados_liberar(ListaEmpleados *lista);
int empleados_agregar(Biblioteca *b, const char *codigo, const char *nombre,
                      const char *cargo, const char *telefono,
                      char *error, int tam);
int empleados_modificar(Biblioteca *b, int indice, const char *nombre,
                        const char *cargo, const char *telefono,
                        char *error, int tam);
int empleados_eliminar(Biblioteca *b, int indice, char *error, int tam);
Empleado *empleados_buscar_codigo(ListaEmpleados *lista, const char *codigo);
int empleados_indice_codigo(const ListaEmpleados *lista, const char *codigo);
int empleados_contar_activos(const Biblioteca *b, const char *codigo);

#endif
