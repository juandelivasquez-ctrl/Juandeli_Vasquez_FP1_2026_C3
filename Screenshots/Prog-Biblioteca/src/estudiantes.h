#ifndef ESTUDIANTES_H
#define ESTUDIANTES_H

#include "modelo.h"

void estudiantes_iniciar(ListaEstudiantes *lista);
void estudiantes_liberar(ListaEstudiantes *lista);
int estudiantes_agregar(Biblioteca *b, const char *matricula, const char *nombre,
                        const char *carrera, const char *telefono,
                        char *error, int tam);
int estudiantes_modificar(Biblioteca *b, int indice, const char *nombre,
                          const char *carrera, const char *telefono,
                          char *error, int tam);
int estudiantes_eliminar(Biblioteca *b, int indice, char *error, int tam);
Estudiante *estudiantes_buscar_matricula(ListaEstudiantes *lista,
                                         const char *matricula);
int estudiantes_indice_matricula(const ListaEstudiantes *lista,
                                 const char *matricula);
int estudiantes_contar_activos(const Biblioteca *b, const char *matricula);

#endif
