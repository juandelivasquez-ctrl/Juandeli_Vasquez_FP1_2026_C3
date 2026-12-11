#include <stdio.h>
#include <string.h>

#include "empleados.h"
#include "estudiantes.h"
#include "fechas.h"
#include "json.h"
#include "libros.h"
#include "memoria.h"
#include "modelo.h"
#include "prestamos.h"
#include "validacion.h"

static int total = 0;
static int fallos = 0;

static void chequear(int condicion, const char *nombre)
{
    total++;
    if (condicion) {
        printf("[OK]    %s\n", nombre);
    } else {
        printf("[FALLO] %s\n", nombre);
        fallos++;
    }
}

static Fecha fecha(int anio, int mes, int dia)
{
    Fecha f;

    f.anio = anio;
    f.mes = mes;
    f.dia = dia;
    return f;
}

static void probar_fechas(void)
{
    Fecha f;
    char texto[16];

    chequear(es_bisiesto(2024), "fechas: 2024 es bisiesto");
    chequear(!es_bisiesto(2023), "fechas: 2023 no es bisiesto");
    chequear(!es_bisiesto(1900), "fechas: 1900 no es bisiesto");
    chequear(es_bisiesto(2000), "fechas: 2000 es bisiesto");

    f = fecha_sumar_dias(fecha(2024, 2, 28), 1);
    chequear(f.anio == 2024 && f.mes == 2 && f.dia == 29,
             "fechas: 2024-02-28 + 1 = 2024-02-29");

    f = fecha_sumar_dias(fecha(2023, 2, 28), 1);
    chequear(f.anio == 2023 && f.mes == 3 && f.dia == 1,
             "fechas: 2023-02-28 + 1 = 2023-03-01");

    f = fecha_sumar_dias(fecha(2024, 12, 31), 7);
    chequear(f.anio == 2025 && f.mes == 1 && f.dia == 7,
             "fechas: 2024-12-31 + 7 = 2025-01-07");

    f = fecha_sumar_dias(fecha(1900, 2, 28), 1);
    chequear(f.anio == 1900 && f.mes == 3 && f.dia == 1,
             "fechas: 1900-02-28 + 1 = 1900-03-01");

    f = fecha_sumar_dias(fecha(2000, 2, 28), 1);
    chequear(f.anio == 2000 && f.mes == 2 && f.dia == 29,
             "fechas: 2000-02-28 + 1 = 2000-02-29");

    chequear(fecha_valida(fecha(2024, 2, 29)), "fechas: 2024-02-29 es valida");
    chequear(!fecha_valida(fecha(2023, 2, 29)), "fechas: 2023-02-29 no es valida");
    chequear(!fecha_valida(fecha(2026, 4, 31)), "fechas: 2026-04-31 no es valida");
    chequear(!fecha_valida(fecha(2026, 13, 1)), "fechas: mes 13 no es valido");
    chequear(!fecha_valida(fecha(2026, 1, 0)), "fechas: dia 0 no es valido");

    chequear(fecha_comparar(fecha(2026, 12, 8), fecha(2026, 12, 8)) == 0,
             "fechas: fechas iguales");
    chequear(fecha_comparar(fecha(2026, 12, 9), fecha(2026, 12, 8)) > 0,
             "fechas: fecha posterior");
    chequear(dias_diferencia(fecha(2026, 12, 1), fecha(2026, 12, 5)) == 4,
             "fechas: 4 dias de atraso");

    fecha_a_texto(fecha(2026, 12, 9), texto, (int)sizeof texto);
    chequear(strcmp(texto, "2026-12-09") == 0, "fechas: formato AAAA-MM-DD");
    chequear(fecha_desde_texto("2026-12-09", &f) &&
             f.anio == 2026 && f.mes == 12 && f.dia == 9,
             "fechas: lectura de texto ISO");
    chequear(!fecha_desde_texto("2026-2-9", &f),
             "fechas: rechaza formato incompleto");
}

static void probar_validacion(void)
{
    int numero;
    char error[128];

    chequear(validar_isbn("0123456789"), "validacion: ISBN de 10 digitos");
    chequear(validar_isbn("9780306406157"), "validacion: ISBN de 13 digitos");
    chequear(validar_isbn("012345678X"), "validacion: ISBN-10 con X final");
    chequear(!validar_isbn("12345"), "validacion: ISBN corto invalido");
    chequear(!validar_isbn("012345678X9"), "validacion: ISBN-10 con X intermedia");
    chequear(!validar_isbn("012-3456789"), "validacion: ISBN con guiones");

    chequear(validar_telefono("809-555-1234"), "validacion: telefono con guiones");
    chequear(validar_telefono("+1 (809) 555-1234"), "validacion: telefono internacional");
    chequear(!validar_telefono("12345"), "validacion: telefono corto");
    chequear(!validar_telefono("809-ABC-1234"), "validacion: telefono con letras");

    chequear(validar_entero("5", 1, 9999, &numero) && numero == 5,
             "validacion: entero valido");
    chequear(!validar_entero("0", 1, 9999, &numero), "validacion: cero invalido");
    chequear(!validar_entero("-3", 1, 9999, &numero), "validacion: negativo invalido");
    chequear(!validar_entero("2.5", 1, 9999, &numero), "validacion: decimal invalido");
    chequear(!validar_entero("cinco", 1, 9999, &numero), "validacion: texto invalido");

    chequear(validar_matricula("20261234"), "validacion: matricula valida");
    chequear(!validar_matricula("12"), "validacion: matricula corta");
    chequear(validar_codigo("E01"), "validacion: codigo valido");
    chequear(!validar_codigo("E 01"), "validacion: codigo con espacio");

    chequear(validar_texto("Ficciones", 1, MAX_TITULO, "Titulo", error,
                           (int)sizeof error),
             "validacion: texto obligatorio valido");
    chequear(!validar_texto("   ", 1, MAX_TITULO, "Titulo", error,
                            (int)sizeof error),
             "validacion: texto solo con espacios");

    chequear(texto_contiene("Cien anos de soledad", "ANOS"),
             "validacion: busqueda sin distinguir mayusculas");
    chequear(!texto_contiene("Ficciones", "poesia"),
             "validacion: busqueda sin coincidencia");
    chequear(textos_iguales("E01", "e01"),
             "validacion: comparacion de claves sin mayusculas");
}

static void probar_datos(void)
{
    Biblioteca b;
    char error[160];

    biblioteca_iniciar(&b);
    chequear(libros_agregar(&b, "0123456789", "Ficciones", "J. Borges", 2,
                            error, (int)sizeof error),
             "datos: alta de libro");
    chequear(libros_agregar(&b, "9780306406157", "El Aleph", "J. Borges", 1,
                            error, (int)sizeof error),
             "datos: segundo libro");
    chequear(!libros_agregar(&b, "0123456789", "Otro", "Nadie", 1,
                             error, (int)sizeof error),
             "datos: rechaza ISBN duplicado");
    chequear(!libros_agregar(&b, "123", "Malo", "Nadie", 1,
                             error, (int)sizeof error),
             "datos: rechaza ISBN invalido");

    chequear(estudiantes_agregar(&b, "20261234", "Ana Perez",
                                 "Ing. Sistemas", "809-555-1234",
                                 error, (int)sizeof error),
             "datos: alta de estudiante");
    chequear(estudiantes_agregar(&b, "20265678", "Luis Diaz",
                                 "Ing. Industrial", "809-555-5678",
                                 error, (int)sizeof error),
             "datos: segundo estudiante");
    chequear(!estudiantes_agregar(&b, "20261234", "Otra", "Otra",
                                  "809-555-0000", error, (int)sizeof error),
             "datos: rechaza matricula duplicada");
    chequear(!estudiantes_agregar(&b, "123", "Corto", "Otra",
                                  "809-555-0000", error, (int)sizeof error),
             "datos: rechaza matricula corta");

    chequear(empleados_agregar(&b, "E01", "Luis Diaz", "Bibliotecario",
                               "809-555-9876", error, (int)sizeof error),
             "datos: alta de empleado");
    chequear(!empleados_agregar(&b, "E01", "Otro", "Otro", "809-555-0000",
                                error, (int)sizeof error),
             "datos: rechaza codigo duplicado");
    chequear(!empleados_agregar(&b, "E 02", "Otro", "Otro", "809-555-0000",
                                error, (int)sizeof error),
             "datos: rechaza codigo con espacio");

    chequear(libros_modificar(&b, 0, "Ficciones II", "J. L. Borges", 3,
                              error, (int)sizeof error),
             "datos: modificar libro");
    chequear(estudiantes_modificar(&b, 0, "Ana M. Perez", "Ing. Sistemas",
                                   "809-555-1111", error, (int)sizeof error),
             "datos: modificar estudiante");
    chequear(empleados_modificar(&b, 0, "Luis A. Diaz", "Jefe",
                                 "809-555-2222", error, (int)sizeof error),
             "datos: modificar empleado");

    biblioteca_liberar(&b);
    chequear(mem_bloques_activos() == 0, "memoria: datos sin bloques activos");
}

static void probar_prestamos(void)
{
    Biblioteca b;
    Biblioteca c;
    char error[160];
    char mensaje[160];
    Libro *libro;
    Fecha hoy;
    Fecha limite;
    Fecha inicio;

    biblioteca_iniciar(&b);
    libros_agregar(&b, "0123456789", "Ficciones", "J. Borges", 2,
                   error, (int)sizeof error);
    libros_agregar(&b, "9780306406157", "El Aleph", "J. Borges", 1,
                   error, (int)sizeof error);
    estudiantes_agregar(&b, "20261234", "Ana Perez", "Ing. Sistemas",
                        "809-555-1234", error, (int)sizeof error);
    estudiantes_agregar(&b, "20265678", "Luis Diaz", "Ing. Industrial",
                        "809-555-5678", error, (int)sizeof error);
    empleados_agregar(&b, "E01", "Luis Diaz", "Bibliotecario",
                      "809-555-9876", error, (int)sizeof error);

    chequear(prestamos_crear(&b, "20261234", "0123456789", "E01",
                             error, (int)sizeof error),
             "prestamos: alta valida");
    libro = libros_buscar_isbn(&b.libros, "0123456789");
    chequear(libro != NULL && libro->disponibles == 1,
             "prestamos: descuenta un ejemplar");

    chequear(prestamos_crear(&b, "20265678", "0123456789", "E01",
                             error, (int)sizeof error),
             "prestamos: segundo prestamo valido");
    chequear(libro != NULL && libro->disponibles == 0,
             "prestamos: libro queda sin ejemplares");

    chequear(!prestamos_crear(&b, "20265678", "0123456789", "E01",
                              error, (int)sizeof error),
             "prestamos: rechaza libro sin ejemplares");
    chequear(strstr(error, "ejemplares") != NULL,
             "prestamos: mensaje de sin ejemplares");

    chequear(!libros_eliminar(&b, 0, error, (int)sizeof error),
             "prestamos: no elimina libro con prestamo activo");
    chequear(!estudiantes_eliminar(&b, 0, error, (int)sizeof error),
             "prestamos: no elimina estudiante con prestamo activo");
    chequear(!empleados_eliminar(&b, 0, error, (int)sizeof error),
             "prestamos: no elimina empleado con prestamo activo");

    chequear(prestamos_devolver(&b, 1, mensaje, (int)sizeof mensaje),
             "prestamos: devolucion valida");
    chequear(libro != NULL && libro->disponibles == 1,
             "prestamos: repone el ejemplar");
    chequear(!prestamos_devolver(&b, 1, mensaje, (int)sizeof mensaje),
             "prestamos: no devuelve dos veces");

    chequear(estudiantes_eliminar(&b, 0, error, (int)sizeof error),
             "datos: elimina estudiante sin prestamos activos");
    biblioteca_liberar(&b);

    biblioteca_iniciar(&c);
    libros_agregar(&c, "1111111111", "Libro vencido", "Autor", 1,
                   error, (int)sizeof error);
    estudiantes_agregar(&c, "20260001", "Estudiante", "Carrera",
                        "809-555-0001", error, (int)sizeof error);
    empleados_agregar(&c, "E02", "Empleado", "Cargo", "809-555-0002",
                      error, (int)sizeof error);

    hoy = fecha_actual();
    limite = fecha_sumar_dias(hoy, -3);
    inicio = fecha_sumar_dias(limite, -7);
    chequear(prestamos_insertar(&c, 1, "20260001", "1111111111", "E02",
                                inicio, limite, (Fecha){0, 0, 0}, 0,
                                error, (int)sizeof error),
             "prestamos: inserta prestamo historico");
    chequear(!prestamos_crear(&c, "20260001", "1111111111", "E02",
                              error, (int)sizeof error),
             "prestamos: bloquea estudiante con prestamo vencido");
    chequear(strstr(error, "vencido") != NULL,
             "prestamos: mensaje de morosidad");

    chequear(prestamos_devolver(&c, 1, mensaje, (int)sizeof mensaje),
             "prestamos: devolucion con atraso");
    chequear(strstr(mensaje, "Atraso") != NULL,
             "prestamos: informa dias de atraso");
    biblioteca_liberar(&c);

    chequear(mem_bloques_activos() == 0,
             "memoria: prestamos sin bloques activos");
}

static int escribir_archivo(const char *ruta, const char *contenido)
{
    FILE *archivo = fopen(ruta, "wb");

    if (archivo == NULL) {
        return 0;
    }
    fputs(contenido, archivo);
    return fclose(archivo) == 0;
}

static void probar_json(void)
{
    Biblioteca b;
    Biblioteca c;
    char error[256];
    char mensaje[160];
    char titulo[64];
    int i;

    biblioteca_iniciar(&b);
    libros_agregar(&b, "0123456789", "Ficciones", "J. Borges", 2,
                   error, (int)sizeof error);
    libros_agregar(&b, "9780306406157", "El Aleph", "J. Borges", 1,
                   error, (int)sizeof error);
    estudiantes_agregar(&b, "20261234", "Ana Perez", "Ing. Sistemas",
                        "809-555-1234", error, (int)sizeof error);
    estudiantes_agregar(&b, "20265678", "Luis Diaz", "Ing. Industrial",
                        "809-555-5678", error, (int)sizeof error);
    empleados_agregar(&b, "E01", "Luis Diaz", "Bibliotecario",
                      "809-555-9876", error, (int)sizeof error);
    prestamos_crear(&b, "20261234", "0123456789", "E01",
                    error, (int)sizeof error);
    prestamos_crear(&b, "20265678", "9780306406157", "E01",
                    error, (int)sizeof error);
    prestamos_devolver(&b, 2, mensaje, (int)sizeof mensaje);

    chequear(json_guardar(&b, "pruebas_tmp.json", error, (int)sizeof error),
             "json: guarda biblioteca completa");

    biblioteca_iniciar(&c);
    chequear(json_cargar(&c, "pruebas_tmp.json", error,
                         (int)sizeof error) == JSON_OK,
             "json: carga el archivo guardado");
    chequear(c.libros.cantidad == 2 && c.estudiantes.cantidad == 2 &&
             c.empleados.cantidad == 1 && c.prestamos.cantidad == 2,
             "json: recupera todas las listas");
    chequear(c.siguiente_id == b.siguiente_id, "json: recupera siguiente_id");
    chequear(c.prestamos.datos[0].devuelto == 0 &&
             c.prestamos.datos[1].devuelto == 1,
             "json: recupera estados de prestamo");
    chequear(c.libros.datos[0].disponibles == 1,
             "json: recupera disponibilidad");
    chequear(strcmp(c.estudiantes.datos[0].nombre, "Ana Perez") == 0,
             "json: recupera textos sin perdida");

    chequear(json_guardar(&c, "pruebas_tmp2.json", error,
                          (int)sizeof error),
             "json: vuelve a guardar lo cargado");
    biblioteca_liberar(&c);

    biblioteca_iniciar(&c);
    chequear(json_cargar(&c, "pruebas_tmp2.json", error,
                         (int)sizeof error) == JSON_OK,
             "json: segunda carga estable");
    chequear(c.libros.cantidad == 2 && c.prestamos.cantidad == 2,
             "json: segunda carga conserva datos");
    biblioteca_liberar(&c);

    /* Cadenas con comillas y barras invertidas. */
    biblioteca_iniciar(&c);
    chequear(libros_agregar(&c, "1111111111", "Dijo \"hola\" \\ adios",
                            "Autor", 1, error, (int)sizeof error),
             "json: alta con caracteres especiales");
    chequear(json_guardar(&c, "pruebas_tmp3.json", error,
                          (int)sizeof error),
             "json: guarda caracteres especiales");
    biblioteca_liberar(&c);
    biblioteca_iniciar(&c);
    chequear(json_cargar(&c, "pruebas_tmp3.json", error,
                         (int)sizeof error) == JSON_OK,
             "json: carga caracteres especiales");
    snprintf(titulo, sizeof titulo, "%s", c.libros.datos[0].titulo);
    chequear(strcmp(titulo, "Dijo \"hola\" \\ adios") == 0,
             "json: conserva comillas y barras");
    biblioteca_liberar(&c);

    /* Archivo inexistente. */
    remove("pruebas_no_existe.json");
    biblioteca_iniciar(&c);
    chequear(json_cargar(&c, "pruebas_no_existe.json", error,
                         (int)sizeof error) == JSON_NO_EXISTE,
             "json: informa archivo inexistente");
    biblioteca_liberar(&c);

    /* Archivo danado: la carga falla y no toca la biblioteca destino. */
    chequear(escribir_archivo("pruebas_malo.json",
                              "{\n  \"version\": 1,\n  \"siguiente_id\": 1,\n"
                              "  \"libros\": [ { \"isbn\": \"0123456789\" } ]\n}\n"),
             "json: crea archivo de prueba danado");
    biblioteca_iniciar(&c);
    libros_agregar(&c, "2222222222", "Intacto", "Autor", 1,
                   error, (int)sizeof error);
    chequear(json_cargar(&c, "pruebas_malo.json", error,
                         (int)sizeof error) == JSON_ERROR,
             "json: rechaza archivo danado");
    chequear(error[0] != '\0', "json: explica el error de carga");
    chequear(c.libros.cantidad == 1 &&
             strcmp(c.libros.datos[0].isbn, "2222222222") == 0,
             "json: no modifica la biblioteca al fallar");
    biblioteca_liberar(&c);

    /* Disponibilidad incoherente. */
    chequear(escribir_archivo(
                 "pruebas_incoherente.json",
                 "{\n  \"version\": 1,\n  \"siguiente_id\": 1,\n"
                 "  \"libros\": [ {\"isbn\": \"0123456789\", \"titulo\": \"Uno\","
                 " \"autor\": \"Autor\", \"ejemplares\": 2, \"disponibles\": 0} ],\n"
                 "  \"estudiantes\": [],\n  \"empleados\": [],\n"
                 "  \"prestamos\": []\n}\n"),
             "json: crea archivo incoherente");
    biblioteca_iniciar(&c);
    chequear(json_cargar(&c, "pruebas_incoherente.json", error,
                         (int)sizeof error) == JSON_ERROR,
             "json: rechaza disponibilidad incoherente");
    biblioteca_liberar(&c);

    /* Prestamo que referencia un libro inexistente. */
    chequear(escribir_archivo(
                 "pruebas_referencia.json",
                 "{\n  \"version\": 1,\n  \"siguiente_id\": 5,\n"
                 "  \"libros\": [],\n"
                 "  \"estudiantes\": [ {\"matricula\": \"20261234\","
                 " \"nombre\": \"Ana\", \"carrera\": \"Sistemas\","
                 " \"telefono\": \"809-555-1234\"} ],\n"
                 "  \"empleados\": [ {\"codigo\": \"E01\", \"nombre\": \"Luis\","
                 " \"cargo\": \"Bibliotecario\", \"telefono\": \"809-555-9876\"} ],\n"
                 "  \"prestamos\": [ {\"id\": 1, \"matricula\": \"20261234\","
                 " \"isbn\": \"9999999999\", \"empleado\": \"E01\","
                 " \"prestamo\": \"2026-01-01\", \"limite\": \"2026-01-08\","
                 " \"devolucion\": null} ]\n}\n"),
             "json: crea archivo con referencia rota");
    biblioteca_iniciar(&c);
    chequear(json_cargar(&c, "pruebas_referencia.json", error,
                         (int)sizeof error) == JSON_ERROR,
             "json: rechaza referencia inexistente");
    biblioteca_liberar(&c);

    /* Campo desconocido. */
    chequear(escribir_archivo(
                 "pruebas_campo.json",
                 "{\n  \"version\": 1,\n  \"siguiente_id\": 1,\n"
                 "  \"libros\": [],\n  \"estudiantes\": [],\n"
                 "  \"empleados\": [],\n  \"prestamos\": [],\n"
                 "  \"extra\": 3\n}\n"),
             "json: crea archivo con campo extra");
    biblioteca_iniciar(&c);
    chequear(json_cargar(&c, "pruebas_campo.json", error,
                         (int)sizeof error) == JSON_ERROR,
             "json: rechaza campo desconocido");
    biblioteca_liberar(&c);

    biblioteca_liberar(&b);
    for (i = 1; i <= 3; i++) {
        char ruta[32];

        snprintf(ruta, sizeof ruta, "pruebas_tmp%d.json", i);
        remove(ruta);
    }
    remove("pruebas_malo.json");
    remove("pruebas_incoherente.json");
    remove("pruebas_referencia.json");
    remove("pruebas_campo.json");

    chequear(mem_bloques_activos() == 0,
             "memoria: json sin bloques activos");
}

static void probar_memoria(void)
{
    Biblioteca b;
    char *texto;

    biblioteca_iniciar(&b);
    biblioteca_liberar(&b);

    texto = duplicar_texto("memoria dinamica");
    chequear(texto != NULL && strcmp(texto, "memoria dinamica") == 0,
             "memoria: duplicar texto");
    mem_liberar(texto);

    chequear(mem_bloques_activos() == 0, "memoria: sin bloques activos");
}

int main(void)
{
    printf("PRUEBAS DE FECHAS, VALIDACION Y DATOS\n");
    printf("=====================================\n");
    probar_fechas();
    probar_validacion();
    probar_datos();
    probar_prestamos();
    probar_json();
    probar_memoria();

    printf("\nPruebas ejecutadas: %d\n", total);
    printf("Fallos: %d\n", fallos);
    return fallos == 0 ? 0 : 1;
}
