#ifndef MODELO_H
#define MODELO_H

/* Limites de los campos. Los textos se guardan en memoria exacta. */
#define MAX_TITULO 100
#define MAX_AUTOR 60
#define MAX_NOMBRE 60
#define MAX_CARRERA 60
#define MAX_CARGO 60
#define MAX_TELEFONO 20
#define MAX_ISBN 13
#define MAX_MATRICULA 12
#define MAX_CODIGO 12
#define TAM_LINEA 256
#define FILAS_PAGINA 12
#define ANCHO_PANTALLA 58

typedef struct {
    int anio;
    int mes;
    int dia;
} Fecha;

typedef struct {
    char *isbn;
    char *titulo;
    char *autor;
    int ejemplares;   /* total de ejemplares */
    int disponibles;  /* ejemplares que se pueden prestar */
} Libro;

typedef struct {
    char *matricula;
    char *nombre;
    char *carrera;
    char *telefono;
} Estudiante;

typedef struct {
    char *codigo;
    char *nombre;
    char *cargo;
    char *telefono;
} Empleado;

typedef struct {
    int id;
    char *matricula;
    char *isbn;
    char *codigo_empleado;
    Fecha prestamo;
    Fecha limite;
    Fecha devolucion;
    int devuelto; /* 0 = activo o vencido, 1 = devuelto */
} Prestamo;

typedef struct {
    Libro *datos;
    int cantidad;
    int capacidad;
} ListaLibros;

typedef struct {
    Estudiante *datos;
    int cantidad;
    int capacidad;
} ListaEstudiantes;

typedef struct {
    Empleado *datos;
    int cantidad;
    int capacidad;
} ListaEmpleados;

typedef struct {
    Prestamo *datos;
    int cantidad;
    int capacidad;
} ListaPrestamos;

typedef struct {
    ListaLibros libros;
    ListaEstudiantes estudiantes;
    ListaEmpleados empleados;
    ListaPrestamos prestamos;
    int siguiente_id;
} Biblioteca;

void biblioteca_iniciar(Biblioteca *b);
void biblioteca_liberar(Biblioteca *b);

#endif
