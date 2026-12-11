#include "json.h"

#include "empleados.h"
#include "estudiantes.h"
#include "fechas.h"
#include "libros.h"
#include "memoria.h"
#include "prestamos.h"
#include "validacion.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

/* ------------------------- Escritura del archivo ------------------------- */

static void poner_error(char *error, int tam, const char *formato, ...)
{
    va_list args;

    if (error == NULL || tam <= 0) {
        return;
    }
    va_start(args, formato);
    vsnprintf(error, (size_t)tam, formato, args);
    va_end(args);
}

static void escribir_cadena(FILE *archivo, const char *texto)
{
    const unsigned char *p = (const unsigned char *)texto;

    fputc('"', archivo);
    while (*p != '\0') {
        switch (*p) {
        case '"':
            fputs("\\\"", archivo);
            break;
        case '\\':
            fputs("\\\\", archivo);
            break;
        case '\b':
            fputs("\\b", archivo);
            break;
        case '\f':
            fputs("\\f", archivo);
            break;
        case '\n':
            fputs("\\n", archivo);
            break;
        case '\r':
            fputs("\\r", archivo);
            break;
        case '\t':
            fputs("\\t", archivo);
            break;
        default:
            if (*p < 0x20) {
                fprintf(archivo, "\\u%04x", (unsigned int)*p);
            } else {
                fputc((int)*p, archivo);
            }
            break;
        }
        p++;
    }
    fputc('"', archivo);
}

static void escribir_fecha(FILE *archivo, Fecha f)
{
    char texto[16];

    fecha_a_texto(f, texto, (int)sizeof texto);
    escribir_cadena(archivo, texto);
}

int json_guardar(const Biblioteca *b, const char *ruta, char *error, int tam)
{
    char temporal[512];
    FILE *archivo;
    int i;
    int hubo_error;

    if (b == NULL || ruta == NULL) {
        poner_error(error, tam, "Ruta o biblioteca invalida.");
        return 0;
    }
    if (snprintf(temporal, sizeof temporal, "%s.tmp", ruta) >= (int)sizeof temporal) {
        poner_error(error, tam, "La ruta del archivo es demasiado larga.");
        return 0;
    }

    archivo = fopen(temporal, "wb");
    if (archivo == NULL) {
        poner_error(error, tam, "No se pudo crear %s: %s", temporal,
                    strerror(errno));
        return 0;
    }

    fputs("{\n", archivo);
    fprintf(archivo, "  \"version\": 1,\n");
    fprintf(archivo, "  \"siguiente_id\": %d,\n", b->siguiente_id);

    fputs("  \"libros\": [", archivo);
    for (i = 0; i < b->libros.cantidad; i++) {
        const Libro *libro = &b->libros.datos[i];
        fputs(i == 0 ? "\n    " : ",\n    ", archivo);
        fputs("{\"isbn\": ", archivo);
        escribir_cadena(archivo, libro->isbn);
        fputs(", \"titulo\": ", archivo);
        escribir_cadena(archivo, libro->titulo);
        fputs(", \"autor\": ", archivo);
        escribir_cadena(archivo, libro->autor);
        fprintf(archivo, ", \"ejemplares\": %d, \"disponibles\": %d}",
                libro->ejemplares, libro->disponibles);
    }
    fputs(b->libros.cantidad > 0 ? "\n  ],\n" : "],\n", archivo);

    fputs("  \"estudiantes\": [", archivo);
    for (i = 0; i < b->estudiantes.cantidad; i++) {
        const Estudiante *e = &b->estudiantes.datos[i];
        fputs(i == 0 ? "\n    " : ",\n    ", archivo);
        fputs("{\"matricula\": ", archivo);
        escribir_cadena(archivo, e->matricula);
        fputs(", \"nombre\": ", archivo);
        escribir_cadena(archivo, e->nombre);
        fputs(", \"carrera\": ", archivo);
        escribir_cadena(archivo, e->carrera);
        fputs(", \"telefono\": ", archivo);
        escribir_cadena(archivo, e->telefono);
        fputs("}", archivo);
    }
    fputs(b->estudiantes.cantidad > 0 ? "\n  ],\n" : "],\n", archivo);

    fputs("  \"empleados\": [", archivo);
    for (i = 0; i < b->empleados.cantidad; i++) {
        const Empleado *e = &b->empleados.datos[i];
        fputs(i == 0 ? "\n    " : ",\n    ", archivo);
        fputs("{\"codigo\": ", archivo);
        escribir_cadena(archivo, e->codigo);
        fputs(", \"nombre\": ", archivo);
        escribir_cadena(archivo, e->nombre);
        fputs(", \"cargo\": ", archivo);
        escribir_cadena(archivo, e->cargo);
        fputs(", \"telefono\": ", archivo);
        escribir_cadena(archivo, e->telefono);
        fputs("}", archivo);
    }
    fputs(b->empleados.cantidad > 0 ? "\n  ],\n" : "],\n", archivo);

    fputs("  \"prestamos\": [", archivo);
    for (i = 0; i < b->prestamos.cantidad; i++) {
        const Prestamo *p = &b->prestamos.datos[i];
        fputs(i == 0 ? "\n    " : ",\n    ", archivo);
        fprintf(archivo, "{\"id\": %d, \"matricula\": ", p->id);
        escribir_cadena(archivo, p->matricula);
        fputs(", \"isbn\": ", archivo);
        escribir_cadena(archivo, p->isbn);
        fputs(", \"empleado\": ", archivo);
        escribir_cadena(archivo, p->codigo_empleado);
        fputs(", \"prestamo\": ", archivo);
        escribir_fecha(archivo, p->prestamo);
        fputs(", \"limite\": ", archivo);
        escribir_fecha(archivo, p->limite);
        fputs(", \"devolucion\": ", archivo);
        if (p->devuelto) {
            escribir_fecha(archivo, p->devolucion);
        } else {
            fputs("null", archivo);
        }
        fputs("}", archivo);
    }
    fputs(b->prestamos.cantidad > 0 ? "\n  ]\n" : "]\n", archivo);
    fputs("}\n", archivo);

    hubo_error = ferror(archivo);
    if (fclose(archivo) != 0 || hubo_error) {
        remove(temporal);
        poner_error(error, tam, "No se pudo escribir el archivo temporal.");
        return 0;
    }

    if (!MoveFileExA(temporal, ruta, MOVEFILE_REPLACE_EXISTING)) {
        remove(temporal);
        poner_error(error, tam,
                    "No se pudo reemplazar %s (codigo %lu).", ruta,
                    (unsigned long)GetLastError());
        return 0;
    }

    return 1;
}

/* --------------------------- Lectura del archivo --------------------------- */

typedef struct {
    const char *inicio;
    const char *p;
    int linea;
    int columna;
    int fallo;
    char error[256];
} Lector;

static void lector_error(Lector *l, const char *mensaje)
{
    if (!l->fallo) {
        l->fallo = 1;
        snprintf(l->error, sizeof l->error, "linea %d, columna %d: %s",
                 l->linea, l->columna, mensaje);
    }
}

static void avanzar(Lector *l)
{
    if (*l->p == '\0') {
        return;
    }
    if (*l->p == '\n') {
        l->linea++;
        l->columna = 1;
    } else {
        l->columna++;
    }
    l->p++;
}

static void saltar_espacios(Lector *l)
{
    while (*l->p == ' ' || *l->p == '\t' || *l->p == '\r' || *l->p == '\n') {
        avanzar(l);
    }
}

static int esperar(Lector *l, char esperado, const char *mensaje)
{
    saltar_espacios(l);
    if (*l->p == esperado) {
        avanzar(l);
        return 1;
    }
    lector_error(l, mensaje);
    return 0;
}

static int leer_entero(Lector *l, int *salida)
{
    long valor = 0;
    int signo = 1;

    saltar_espacios(l);
    if (*l->p == '-') {
        signo = -1;
        avanzar(l);
    }
    if (!isdigit((unsigned char)*l->p)) {
        lector_error(l, "se esperaba un numero entero");
        return 0;
    }

    while (isdigit((unsigned char)*l->p)) {
        valor = valor * 10 + (*l->p - '0');
        if (valor > INT_MAX) {
            lector_error(l, "numero entero fuera de rango");
            return 0;
        }
        avanzar(l);
    }

    *salida = (int)(signo * valor);
    return 1;
}

static int leer_null(Lector *l)
{
    saltar_espacios(l);
    if (strncmp(l->p, "null", 4) == 0) {
        avanzar(l);
        avanzar(l);
        avanzar(l);
        avanzar(l);
        return 1;
    }
    lector_error(l, "se esperaba null");
    return 0;
}

static int valor_hex(char c)
{
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    return -1;
}

static int agregar_utf8(char *destino, int *n, int tam, unsigned int codigo)
{
    if (codigo < 0x80) {
        if (*n + 1 >= tam) {
            return 0;
        }
        destino[(*n)++] = (char)codigo;
    } else if (codigo < 0x800) {
        if (*n + 2 >= tam) {
            return 0;
        }
        destino[(*n)++] = (char)(0xC0 | (codigo >> 6));
        destino[(*n)++] = (char)(0x80 | (codigo & 0x3F));
    } else if (codigo < 0x10000) {
        if (*n + 3 >= tam) {
            return 0;
        }
        destino[(*n)++] = (char)(0xE0 | (codigo >> 12));
        destino[(*n)++] = (char)(0x80 | ((codigo >> 6) & 0x3F));
        destino[(*n)++] = (char)(0x80 | (codigo & 0x3F));
    } else {
        return 0;
    }
    return 1;
}

static int leer_cadena(Lector *l, char *destino, int tam)
{
    int n = 0;

    saltar_espacios(l);
    if (*l->p != '"') {
        lector_error(l, "se esperaba una cadena");
        return 0;
    }
    avanzar(l);

    while (*l->p != '"') {
        unsigned char c = (unsigned char)*l->p;

        if (c == '\0') {
            lector_error(l, "cadena sin cerrar");
            return 0;
        }
        if (c < 0x20) {
            lector_error(l, "caracter de control sin escapar");
            return 0;
        }

        if (c == '\\') {
            char escape;
            char traducido = '\0';

            avanzar(l);
            escape = *l->p;
            if (escape == '\0') {
                lector_error(l, "escape incompleto");
                return 0;
            }

            if (escape == 'u') {
                unsigned int codigo = 0;
                int i;

                avanzar(l);
                for (i = 0; i < 4; i++) {
                    int valor = valor_hex(*l->p);
                    if (valor < 0) {
                        lector_error(l, "secuencia unicode invalida");
                        return 0;
                    }
                    codigo = codigo * 16 + (unsigned int)valor;
                    avanzar(l);
                }
                if (codigo == 0 || (codigo >= 0xD800 && codigo <= 0xDFFF)) {
                    lector_error(l, "secuencia unicode no soportada");
                    return 0;
                }
                if (!agregar_utf8(destino, &n, tam, codigo)) {
                    lector_error(l, "texto demasiado largo");
                    return 0;
                }
            } else {
                switch (escape) {
                case '"':
                    traducido = '"';
                    break;
                case '\\':
                    traducido = '\\';
                    break;
                case '/':
                    traducido = '/';
                    break;
                case 'b':
                    traducido = '\b';
                    break;
                case 'f':
                    traducido = '\f';
                    break;
                case 'n':
                    traducido = '\n';
                    break;
                case 'r':
                    traducido = '\r';
                    break;
                case 't':
                    traducido = '\t';
                    break;
                default:
                    lector_error(l, "escape desconocido");
                    return 0;
                }
                avanzar(l);
                if (n + 1 >= tam) {
                    lector_error(l, "texto demasiado largo");
                    return 0;
                }
                destino[n++] = traducido;
            }
        } else {
            if (n + 1 >= tam) {
                lector_error(l, "texto demasiado largo");
                return 0;
            }
            destino[n++] = (char)c;
            avanzar(l);
        }
    }

    avanzar(l);
    destino[n] = '\0';
    return 1;
}

static int leer_fecha(Lector *l, Fecha *fecha)
{
    char texto[16];

    if (!leer_cadena(l, texto, (int)sizeof texto)) {
        return 0;
    }
    if (!fecha_desde_texto(texto, fecha)) {
        lector_error(l, "fecha invalida (se espera AAAA-MM-DD)");
        return 0;
    }
    return 1;
}

static int leer_clave(Lector *l, char *clave, int tam)
{
    return leer_cadena(l, clave, tam);
}

static int parsear_libro(Lector *l, Biblioteca *b)
{
    char isbn[32] = "";
    char titulo[160] = "";
    char autor[96] = "";
    char error[160];
    int ejemplares = -1;
    int disponibles = -1;
    int v_isbn = 0;
    int v_titulo = 0;
    int v_autor = 0;
    int v_ejemplares = 0;
    int v_disponibles = 0;
    char clave[32];

    if (!esperar(l, '{', "se esperaba un objeto de libro")) {
        return 0;
    }

    saltar_espacios(l);
    if (*l->p == '}') {
        lector_error(l, "objeto de libro vacio");
        return 0;
    }

    while (1) {
        if (!leer_clave(l, clave, (int)sizeof clave)) {
            return 0;
        }
        if (!esperar(l, ':', "se esperaba ':'")) {
            return 0;
        }

        if (strcmp(clave, "isbn") == 0) {
            if (v_isbn) {
                lector_error(l, "campo isbn repetido");
                return 0;
            }
            if (!leer_cadena(l, isbn, (int)sizeof isbn)) {
                return 0;
            }
            v_isbn = 1;
        } else if (strcmp(clave, "titulo") == 0) {
            if (v_titulo) {
                lector_error(l, "campo titulo repetido");
                return 0;
            }
            if (!leer_cadena(l, titulo, (int)sizeof titulo)) {
                return 0;
            }
            v_titulo = 1;
        } else if (strcmp(clave, "autor") == 0) {
            if (v_autor) {
                lector_error(l, "campo autor repetido");
                return 0;
            }
            if (!leer_cadena(l, autor, (int)sizeof autor)) {
                return 0;
            }
            v_autor = 1;
        } else if (strcmp(clave, "ejemplares") == 0) {
            if (v_ejemplares) {
                lector_error(l, "campo ejemplares repetido");
                return 0;
            }
            if (!leer_entero(l, &ejemplares)) {
                return 0;
            }
            v_ejemplares = 1;
        } else if (strcmp(clave, "disponibles") == 0) {
            if (v_disponibles) {
                lector_error(l, "campo disponibles repetido");
                return 0;
            }
            if (!leer_entero(l, &disponibles)) {
                return 0;
            }
            v_disponibles = 1;
        } else {
            lector_error(l, "campo desconocido en libro");
            return 0;
        }

        saltar_espacios(l);
        if (*l->p == ',') {
            avanzar(l);
            continue;
        }
        if (*l->p == '}') {
            avanzar(l);
            break;
        }
        lector_error(l, "se esperaba ',' o '}'");
        return 0;
    }

    if (!v_isbn || !v_titulo || !v_autor || !v_ejemplares || !v_disponibles) {
        lector_error(l, "faltan campos obligatorios en el libro");
        return 0;
    }

    recortar(isbn);
    recortar(titulo);
    recortar(autor);

    if (!validar_isbn(isbn) || !validar_texto(titulo, 1, MAX_TITULO, "Titulo",
                                               error, (int)sizeof error) ||
        !validar_texto(autor, 1, MAX_AUTOR, "Autor", error,
                       (int)sizeof error)) {
        lector_error(l, error);
        return 0;
    }
    if (ejemplares < 1 || ejemplares > 9999 || disponibles < 0 ||
        disponibles > ejemplares) {
        lector_error(l, "ejemplares o disponibles fuera de rango");
        return 0;
    }

    if (!libros_agregar(b, isbn, titulo, autor, ejemplares, error,
                        (int)sizeof error)) {
        lector_error(l, error);
        return 0;
    }
    b->libros.datos[b->libros.cantidad - 1].disponibles = disponibles;
    return 1;
}

static int parsear_estudiante(Lector *l, Biblioteca *b)
{
    char matricula[32] = "";
    char nombre[96] = "";
    char carrera[96] = "";
    char telefono[32] = "";
    char error[160];
    int v_matricula = 0;
    int v_nombre = 0;
    int v_carrera = 0;
    int v_telefono = 0;
    char clave[32];

    if (!esperar(l, '{', "se esperaba un objeto de estudiante")) {
        return 0;
    }

    saltar_espacios(l);
    if (*l->p == '}') {
        lector_error(l, "objeto de estudiante vacio");
        return 0;
    }

    while (1) {
        if (!leer_clave(l, clave, (int)sizeof clave)) {
            return 0;
        }
        if (!esperar(l, ':', "se esperaba ':'")) {
            return 0;
        }

        if (strcmp(clave, "matricula") == 0) {
            if (v_matricula) {
                lector_error(l, "campo matricula repetido");
                return 0;
            }
            if (!leer_cadena(l, matricula, (int)sizeof matricula)) {
                return 0;
            }
            v_matricula = 1;
        } else if (strcmp(clave, "nombre") == 0) {
            if (v_nombre) {
                lector_error(l, "campo nombre repetido");
                return 0;
            }
            if (!leer_cadena(l, nombre, (int)sizeof nombre)) {
                return 0;
            }
            v_nombre = 1;
        } else if (strcmp(clave, "carrera") == 0) {
            if (v_carrera) {
                lector_error(l, "campo carrera repetido");
                return 0;
            }
            if (!leer_cadena(l, carrera, (int)sizeof carrera)) {
                return 0;
            }
            v_carrera = 1;
        } else if (strcmp(clave, "telefono") == 0) {
            if (v_telefono) {
                lector_error(l, "campo telefono repetido");
                return 0;
            }
            if (!leer_cadena(l, telefono, (int)sizeof telefono)) {
                return 0;
            }
            v_telefono = 1;
        } else {
            lector_error(l, "campo desconocido en estudiante");
            return 0;
        }

        saltar_espacios(l);
        if (*l->p == ',') {
            avanzar(l);
            continue;
        }
        if (*l->p == '}') {
            avanzar(l);
            break;
        }
        lector_error(l, "se esperaba ',' o '}'");
        return 0;
    }

    if (!v_matricula || !v_nombre || !v_carrera || !v_telefono) {
        lector_error(l, "faltan campos obligatorios en el estudiante");
        return 0;
    }

    recortar(matricula);
    recortar(nombre);
    recortar(carrera);
    recortar(telefono);

    if (!estudiantes_agregar(b, matricula, nombre, carrera, telefono, error,
                             (int)sizeof error)) {
        lector_error(l, error);
        return 0;
    }
    return 1;
}

static int parsear_empleado(Lector *l, Biblioteca *b)
{
    char codigo[32] = "";
    char nombre[96] = "";
    char cargo[96] = "";
    char telefono[32] = "";
    char error[160];
    int v_codigo = 0;
    int v_nombre = 0;
    int v_cargo = 0;
    int v_telefono = 0;
    char clave[32];

    if (!esperar(l, '{', "se esperaba un objeto de empleado")) {
        return 0;
    }

    saltar_espacios(l);
    if (*l->p == '}') {
        lector_error(l, "objeto de empleado vacio");
        return 0;
    }

    while (1) {
        if (!leer_clave(l, clave, (int)sizeof clave)) {
            return 0;
        }
        if (!esperar(l, ':', "se esperaba ':'")) {
            return 0;
        }

        if (strcmp(clave, "codigo") == 0) {
            if (v_codigo) {
                lector_error(l, "campo codigo repetido");
                return 0;
            }
            if (!leer_cadena(l, codigo, (int)sizeof codigo)) {
                return 0;
            }
            v_codigo = 1;
        } else if (strcmp(clave, "nombre") == 0) {
            if (v_nombre) {
                lector_error(l, "campo nombre repetido");
                return 0;
            }
            if (!leer_cadena(l, nombre, (int)sizeof nombre)) {
                return 0;
            }
            v_nombre = 1;
        } else if (strcmp(clave, "cargo") == 0) {
            if (v_cargo) {
                lector_error(l, "campo cargo repetido");
                return 0;
            }
            if (!leer_cadena(l, cargo, (int)sizeof cargo)) {
                return 0;
            }
            v_cargo = 1;
        } else if (strcmp(clave, "telefono") == 0) {
            if (v_telefono) {
                lector_error(l, "campo telefono repetido");
                return 0;
            }
            if (!leer_cadena(l, telefono, (int)sizeof telefono)) {
                return 0;
            }
            v_telefono = 1;
        } else {
            lector_error(l, "campo desconocido en empleado");
            return 0;
        }

        saltar_espacios(l);
        if (*l->p == ',') {
            avanzar(l);
            continue;
        }
        if (*l->p == '}') {
            avanzar(l);
            break;
        }
        lector_error(l, "se esperaba ',' o '}'");
        return 0;
    }

    if (!v_codigo || !v_nombre || !v_cargo || !v_telefono) {
        lector_error(l, "faltan campos obligatorios en el empleado");
        return 0;
    }

    recortar(codigo);
    recortar(nombre);
    recortar(cargo);
    recortar(telefono);

    if (!empleados_agregar(b, codigo, nombre, cargo, telefono, error,
                           (int)sizeof error)) {
        lector_error(l, error);
        return 0;
    }
    return 1;
}

static int parsear_prestamo(Lector *l, Biblioteca *b)
{
    char matricula[32] = "";
    char isbn[32] = "";
    char codigo[32] = "";
    char error[160];
    Fecha prestamo = {0, 0, 0};
    Fecha limite = {0, 0, 0};
    Fecha devolucion = {0, 0, 0};
    int id = -1;
    int devuelto = 0;
    int v_id = 0;
    int v_matricula = 0;
    int v_isbn = 0;
    int v_codigo = 0;
    int v_prestamo = 0;
    int v_limite = 0;
    int v_devolucion = 0;
    char clave[32];

    if (!esperar(l, '{', "se esperaba un objeto de prestamo")) {
        return 0;
    }

    saltar_espacios(l);
    if (*l->p == '}') {
        lector_error(l, "objeto de prestamo vacio");
        return 0;
    }

    while (1) {
        if (!leer_clave(l, clave, (int)sizeof clave)) {
            return 0;
        }
        if (!esperar(l, ':', "se esperaba ':'")) {
            return 0;
        }

        if (strcmp(clave, "id") == 0) {
            if (v_id) {
                lector_error(l, "campo id repetido");
                return 0;
            }
            if (!leer_entero(l, &id)) {
                return 0;
            }
            v_id = 1;
        } else if (strcmp(clave, "matricula") == 0) {
            if (v_matricula) {
                lector_error(l, "campo matricula repetido");
                return 0;
            }
            if (!leer_cadena(l, matricula, (int)sizeof matricula)) {
                return 0;
            }
            v_matricula = 1;
        } else if (strcmp(clave, "isbn") == 0) {
            if (v_isbn) {
                lector_error(l, "campo isbn repetido");
                return 0;
            }
            if (!leer_cadena(l, isbn, (int)sizeof isbn)) {
                return 0;
            }
            v_isbn = 1;
        } else if (strcmp(clave, "empleado") == 0) {
            if (v_codigo) {
                lector_error(l, "campo empleado repetido");
                return 0;
            }
            if (!leer_cadena(l, codigo, (int)sizeof codigo)) {
                return 0;
            }
            v_codigo = 1;
        } else if (strcmp(clave, "prestamo") == 0) {
            if (v_prestamo) {
                lector_error(l, "campo prestamo repetido");
                return 0;
            }
            if (!leer_fecha(l, &prestamo)) {
                return 0;
            }
            v_prestamo = 1;
        } else if (strcmp(clave, "limite") == 0) {
            if (v_limite) {
                lector_error(l, "campo limite repetido");
                return 0;
            }
            if (!leer_fecha(l, &limite)) {
                return 0;
            }
            v_limite = 1;
        } else if (strcmp(clave, "devolucion") == 0) {
            if (v_devolucion) {
                lector_error(l, "campo devolucion repetido");
                return 0;
            }
            saltar_espacios(l);
            if (*l->p == 'n') {
                if (!leer_null(l)) {
                    return 0;
                }
                devuelto = 0;
            } else {
                if (!leer_fecha(l, &devolucion)) {
                    return 0;
                }
                devuelto = 1;
            }
            v_devolucion = 1;
        } else {
            lector_error(l, "campo desconocido en prestamo");
            return 0;
        }

        saltar_espacios(l);
        if (*l->p == ',') {
            avanzar(l);
            continue;
        }
        if (*l->p == '}') {
            avanzar(l);
            break;
        }
        lector_error(l, "se esperaba ',' o '}'");
        return 0;
    }

    if (!v_id || !v_matricula || !v_isbn || !v_codigo || !v_prestamo ||
        !v_limite || !v_devolucion) {
        lector_error(l, "faltan campos obligatorios en el prestamo");
        return 0;
    }

    recortar(matricula);
    recortar(isbn);
    recortar(codigo);

    if (!prestamos_insertar(b, id, matricula, isbn, codigo, prestamo, limite,
                            devolucion, devuelto, error,
                            (int)sizeof error)) {
        lector_error(l, error);
        return 0;
    }
    return 1;
}

static int parsear_lista_libros(Lector *l, Biblioteca *b)
{
    if (!esperar(l, '[', "se esperaba el arreglo de libros")) {
        return 0;
    }
    saltar_espacios(l);
    if (*l->p == ']') {
        avanzar(l);
        return 1;
    }
    while (1) {
        if (!parsear_libro(l, b)) {
            return 0;
        }
        saltar_espacios(l);
        if (*l->p == ',') {
            avanzar(l);
            continue;
        }
        if (*l->p == ']') {
            avanzar(l);
            return 1;
        }
        lector_error(l, "se esperaba ',' o ']'");
        return 0;
    }
}

static int parsear_lista_estudiantes(Lector *l, Biblioteca *b)
{
    if (!esperar(l, '[', "se esperaba el arreglo de estudiantes")) {
        return 0;
    }
    saltar_espacios(l);
    if (*l->p == ']') {
        avanzar(l);
        return 1;
    }
    while (1) {
        if (!parsear_estudiante(l, b)) {
            return 0;
        }
        saltar_espacios(l);
        if (*l->p == ',') {
            avanzar(l);
            continue;
        }
        if (*l->p == ']') {
            avanzar(l);
            return 1;
        }
        lector_error(l, "se esperaba ',' o ']'");
        return 0;
    }
}

static int parsear_lista_empleados(Lector *l, Biblioteca *b)
{
    if (!esperar(l, '[', "se esperaba el arreglo de empleados")) {
        return 0;
    }
    saltar_espacios(l);
    if (*l->p == ']') {
        avanzar(l);
        return 1;
    }
    while (1) {
        if (!parsear_empleado(l, b)) {
            return 0;
        }
        saltar_espacios(l);
        if (*l->p == ',') {
            avanzar(l);
            continue;
        }
        if (*l->p == ']') {
            avanzar(l);
            return 1;
        }
        lector_error(l, "se esperaba ',' o ']'");
        return 0;
    }
}

static int parsear_lista_prestamos(Lector *l, Biblioteca *b)
{
    if (!esperar(l, '[', "se esperaba el arreglo de prestamos")) {
        return 0;
    }
    saltar_espacios(l);
    if (*l->p == ']') {
        avanzar(l);
        return 1;
    }
    while (1) {
        if (!parsear_prestamo(l, b)) {
            return 0;
        }
        saltar_espacios(l);
        if (*l->p == ',') {
            avanzar(l);
            continue;
        }
        if (*l->p == ']') {
            avanzar(l);
            return 1;
        }
        lector_error(l, "se esperaba ',' o ']'");
        return 0;
    }
}

static int validar_cargado(const Biblioteca *b, char *error, int tam)
{
    int i;
    int max_id = 0;

    for (i = 0; i < b->prestamos.cantidad; i++) {
        const Prestamo *p = &b->prestamos.datos[i];

        if (p->id > max_id) {
            max_id = p->id;
        }

        if (!p->devuelto) {
            if (libros_indice_isbn(&b->libros, p->isbn) < 0) {
                poner_error(error, tam,
                            "El prestamo %d referencia un ISBN inexistente.",
                            p->id);
                return 0;
            }
            if (estudiantes_indice_matricula(&b->estudiantes, p->matricula) < 0) {
                poner_error(error, tam,
                            "El prestamo %d referencia una matricula inexistente.",
                            p->id);
                return 0;
            }
            if (empleados_indice_codigo(&b->empleados, p->codigo_empleado) < 0) {
                poner_error(error, tam,
                            "El prestamo %d referencia un empleado inexistente.",
                            p->id);
                return 0;
            }
        }
    }

    if (b->siguiente_id <= max_id) {
        poner_error(error, tam,
                    "siguiente_id debe ser mayor que el ultimo prestamo (%d).",
                    max_id);
        return 0;
    }

    for (i = 0; i < b->libros.cantidad; i++) {
        const Libro *libro = &b->libros.datos[i];
        int activos = prestamos_contar_activos_por_isbn(b, libro->isbn);
        int esperado = libro->ejemplares - activos;

        if (libro->disponibles != esperado || libro->disponibles < 0 ||
            libro->disponibles > libro->ejemplares) {
            poner_error(error, tam,
                        "Disponibilidad incoherente en el libro %s.",
                        libro->isbn);
            return 0;
        }
    }

    return 1;
}

static int parsear_documento(Lector *l, Biblioteca *b)
{
    int version = 0;
    int siguiente_id = -1;
    int v_version = 0;
    int v_siguiente = 0;
    int v_libros = 0;
    int v_estudiantes = 0;
    int v_empleados = 0;
    int v_prestamos = 0;
    char clave[32];

    if (!esperar(l, '{', "se esperaba un objeto JSON")) {
        return 0;
    }

    saltar_espacios(l);
    if (*l->p == '}') {
        lector_error(l, "el documento JSON esta vacio");
        return 0;
    }

    while (1) {
        if (!leer_clave(l, clave, (int)sizeof clave)) {
            return 0;
        }
        if (!esperar(l, ':', "se esperaba ':'")) {
            return 0;
        }

        if (strcmp(clave, "version") == 0) {
            if (v_version) {
                lector_error(l, "campo version repetido");
                return 0;
            }
            if (!leer_entero(l, &version)) {
                return 0;
            }
            v_version = 1;
        } else if (strcmp(clave, "siguiente_id") == 0) {
            if (v_siguiente) {
                lector_error(l, "campo siguiente_id repetido");
                return 0;
            }
            if (!leer_entero(l, &siguiente_id)) {
                return 0;
            }
            v_siguiente = 1;
        } else if (strcmp(clave, "libros") == 0) {
            if (v_libros) {
                lector_error(l, "campo libros repetido");
                return 0;
            }
            if (!parsear_lista_libros(l, b)) {
                return 0;
            }
            v_libros = 1;
        } else if (strcmp(clave, "estudiantes") == 0) {
            if (v_estudiantes) {
                lector_error(l, "campo estudiantes repetido");
                return 0;
            }
            if (!parsear_lista_estudiantes(l, b)) {
                return 0;
            }
            v_estudiantes = 1;
        } else if (strcmp(clave, "empleados") == 0) {
            if (v_empleados) {
                lector_error(l, "campo empleados repetido");
                return 0;
            }
            if (!parsear_lista_empleados(l, b)) {
                return 0;
            }
            v_empleados = 1;
        } else if (strcmp(clave, "prestamos") == 0) {
            if (v_prestamos) {
                lector_error(l, "campo prestamos repetido");
                return 0;
            }
            if (!parsear_lista_prestamos(l, b)) {
                return 0;
            }
            v_prestamos = 1;
        } else {
            lector_error(l, "campo desconocido en el documento");
            return 0;
        }

        saltar_espacios(l);
        if (*l->p == ',') {
            avanzar(l);
            continue;
        }
        if (*l->p == '}') {
            avanzar(l);
            break;
        }
        lector_error(l, "se esperaba ',' o '}'");
        return 0;
    }

    saltar_espacios(l);
    if (*l->p != '\0') {
        lector_error(l, "contenido extra despues del objeto JSON");
        return 0;
    }

    if (!v_version || !v_siguiente || !v_libros || !v_estudiantes ||
        !v_empleados || !v_prestamos) {
        lector_error(l, "faltan campos obligatorios en el documento");
        return 0;
    }
    if (version != 1) {
        lector_error(l, "version de archivo no soportada");
        return 0;
    }
    if (siguiente_id < 1) {
        lector_error(l, "siguiente_id debe ser positivo");
        return 0;
    }

    b->siguiente_id = siguiente_id;
    return 1;
}

int json_cargar(Biblioteca *b, const char *ruta, char *error, int tam)
{
    FILE *archivo;
    long tamano;
    char *buffer;
    const char *inicio;
    size_t leido;
    Lector lector;
    Biblioteca temporal;
    int resultado;

    if (b == NULL || ruta == NULL) {
        poner_error(error, tam, "Ruta o biblioteca invalida.");
        return JSON_ERROR;
    }

    archivo = fopen(ruta, "rb");
    if (archivo == NULL) {
        if (errno == ENOENT) {
            return JSON_NO_EXISTE;
        }
        poner_error(error, tam, "No se pudo abrir %s: %s", ruta,
                    strerror(errno));
        return JSON_ERROR;
    }

    if (fseek(archivo, 0, SEEK_END) != 0) {
        fclose(archivo);
        poner_error(error, tam, "No se pudo leer el tamano de %s.", ruta);
        return JSON_ERROR;
    }
    tamano = ftell(archivo);
    if (tamano < 0 || fseek(archivo, 0, SEEK_SET) != 0) {
        fclose(archivo);
        poner_error(error, tam, "No se pudo leer el tamano de %s.", ruta);
        return JSON_ERROR;
    }

    buffer = (char *)mem_reservar((size_t)tamano + 1);
    if (buffer == NULL) {
        fclose(archivo);
        poner_error(error, tam, "No hay memoria para leer %s.", ruta);
        return JSON_ERROR;
    }

    leido = fread(buffer, 1, (size_t)tamano, archivo);
    fclose(archivo);
    if (leido != (size_t)tamano) {
        mem_liberar(buffer);
        poner_error(error, tam, "No se pudo leer completo %s.", ruta);
        return JSON_ERROR;
    }
    buffer[leido] = '\0';

    inicio = buffer;
    if (leido >= 3 && (unsigned char)inicio[0] == 0xEF &&
        (unsigned char)inicio[1] == 0xBB && (unsigned char)inicio[2] == 0xBF) {
        inicio += 3;
    }

    lector.inicio = buffer;
    lector.p = inicio;
    lector.linea = 1;
    lector.columna = 1;
    lector.fallo = 0;
    lector.error[0] = '\0';

    biblioteca_iniciar(&temporal);
    resultado = parsear_documento(&lector, &temporal);

    if (resultado) {
        char error_validacion[256];

        if (!validar_cargado(&temporal, error_validacion,
                             (int)sizeof error_validacion)) {
            poner_error(error, tam, "%s", error_validacion);
            resultado = 0;
        }
    }

    if (!resultado) {
        if (lector.fallo) {
            poner_error(error, tam, "%s: %s", ruta, lector.error);
        } else if (error == NULL || error[0] == '\0') {
            poner_error(error, tam, "%s: archivo JSON invalido.", ruta);
        }
        biblioteca_liberar(&temporal);
        mem_liberar(buffer);
        return JSON_ERROR;
    }

    biblioteca_liberar(b);
    *b = temporal;
    mem_liberar(buffer);
    return JSON_OK;
}
