#include "tui.h"

#include "empleados.h"
#include "estudiantes.h"
#include "fechas.h"
#include "json.h"
#include "libros.h"
#include "prestamos.h"
#include "validacion.h"

#include <conio.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

#define ANCHO_CONTENIDO 58
#define FILAS_LISTA 12

/* ------------------------- Utilidades de consola ------------------------- */

static void limpiar(void)
{
    system("cls");
}

static void ir_a(int x, int y)
{
    COORD posicion;

    posicion.X = (SHORT)x;
    posicion.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), posicion);
}

static void cursor_visible(int visible)
{
    CONSOLE_CURSOR_INFO info;
    HANDLE salida = GetStdHandle(STD_OUTPUT_HANDLE);

    if (GetConsoleCursorInfo(salida, &info)) {
        info.bVisible = visible ? TRUE : FALSE;
        SetConsoleCursorInfo(salida, &info);
    }
}

void tui_configurar(void)
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}

/* --------------------------- Texto y dibujo --------------------------- */

static int longitud_utf8(const char *texto)
{
    int total = 0;

    while (*texto != '\0') {
        if (((unsigned char)*texto & 0xC0) != 0x80) {
            total++;
        }
        texto++;
    }
    return total;
}

static size_t corte_utf8(const char *texto, int columnas)
{
    size_t i = 0;
    int usadas = 0;

    while (texto[i] != '\0' && usadas < columnas) {
        unsigned char c = (unsigned char)texto[i];
        size_t bytes = 1;

        if ((c & 0xE0) == 0xC0) {
            bytes = 2;
        } else if ((c & 0xF0) == 0xE0) {
            bytes = 3;
        } else if ((c & 0xF8) == 0xF0) {
            bytes = 4;
        }
        i += bytes;
        usadas++;
    }
    return i;
}

/* Imprime una linea completa de 58 columnas entre barras verticales. */
static void linea(const char *contenido)
{
    const char *p = contenido;
    int columnas = 0;

    putchar('|');
    while (*p != '\0' && columnas < ANCHO_CONTENIDO) {
        unsigned char c = (unsigned char)*p;
        size_t bytes = 1;

        if ((c & 0xE0) == 0xC0) {
            bytes = 2;
        } else if ((c & 0xF0) == 0xE0) {
            bytes = 3;
        } else if ((c & 0xF8) == 0xF0) {
            bytes = 4;
        }
        fwrite(p, 1, bytes, stdout);
        p += bytes;
        columnas++;
    }
    while (columnas < ANCHO_CONTENIDO) {
        putchar(' ');
        columnas++;
    }
    fputs("|\n", stdout);
}

static void borde(void)
{
    puts("+----------------------------------------------------------+");
}

static void agregar_texto(char *destino, size_t tam, int *usado,
                          const char *texto, int ancho, int derecha)
{
    int disponibles = longitud_utf8(texto);
    int relleno;
    size_t corte;
    int i;

    if (disponibles > ancho) {
        disponibles = ancho;
    }
    relleno = ancho - disponibles;
    if (*usado + ancho + 1 >= (int)tam) {
        return;
    }

    if (derecha) {
        for (i = 0; i < relleno; i++) {
            destino[(*usado)++] = ' ';
        }
        corte = corte_utf8(texto, disponibles);
        memcpy(destino + *usado, texto, corte);
        *usado += (int)corte;
    } else {
        corte = corte_utf8(texto, disponibles);
        memcpy(destino + *usado, texto, corte);
        *usado += (int)corte;
        for (i = 0; i < relleno; i++) {
            destino[(*usado)++] = ' ';
        }
    }
    destino[*usado] = '\0';
}

static void encabezado(const char *titulo)
{
    char fecha[16];
    char contenido[160];
    int usado;
    Fecha hoy = fecha_actual();

    fecha_a_texto(hoy, fecha, (int)sizeof fecha);

    usado = snprintf(contenido, sizeof contenido, " %s", titulo);
    if (usado < 0) {
        usado = 0;
        contenido[0] = '\0';
    }
    while (usado < ANCHO_CONTENIDO - 18) {
        contenido[usado++] = ' ';
        contenido[usado] = '\0';
    }
    snprintf(contenido + usado, sizeof contenido - (size_t)usado,
             "Fecha: %s ", fecha);
    linea(contenido);
}

/* ------------------------- Edicion de campos ------------------------- */

static int editar_campo(int x, int y, int ancho, int maximo, char *texto)
{
    int largo = (int)strlen(texto);
    int inicio = 0;
    int i;

    if (largo > maximo) {
        largo = maximo;
        texto[largo] = '\0';
    }
    if (largo > ancho) {
        inicio = largo - ancho;
    }

    for (;;) {
        int tecla;

        while (inicio > 0 && ((unsigned char)texto[inicio] & 0xC0) == 0x80) {
            inicio--;
        }

        ir_a(x, y);
        cursor_visible(1);
        for (i = 0; i < ancho; i++) {
            int indice = inicio + i;

            if (indice < largo) {
                putchar(texto[indice]);
            } else {
                putchar(' ');
            }
        }
        ir_a(x + (largo - inicio), y);

        tecla = _getch();
        if (tecla == 13 || tecla == 9) {
            return 1;
        }
        if (tecla == 27) {
            return 0;
        }
        if (tecla == 8) {
            if (largo > 0) {
                largo--;
                while (largo > 0 &&
                       ((unsigned char)texto[largo] & 0xC0) == 0x80) {
                    largo--;
                }
                texto[largo] = '\0';
                if (inicio > largo) {
                    inicio = largo;
                }
                if (largo - inicio > ancho) {
                    inicio = largo - ancho;
                }
            }
        } else if (tecla == 0 || tecla == 224) {
            _getch();
        } else if (tecla >= 32 && tecla <= 255) {
            if (largo < maximo) {
                texto[largo++] = (char)tecla;
                texto[largo] = '\0';
                if (largo - inicio > ancho) {
                    inicio = largo - ancho;
                }
            }
        }
    }
}

static void fila_campo(const char *etiqueta, int ancho, const char *valor)
{
    char contenido[256];
    int usado = 0;

    agregar_texto(contenido, sizeof contenido, &usado, "   ", 3, 0);
    agregar_texto(contenido, sizeof contenido, &usado, etiqueta, 13, 0);
    agregar_texto(contenido, sizeof contenido, &usado, "[", 1, 0);
    agregar_texto(contenido, sizeof contenido, &usado, valor, ancho, 0);
    agregar_texto(contenido, sizeof contenido, &usado, "]", 1, 0);
    linea(contenido);
}

static void fila_campo_ancha(const char *etiqueta, int ancho, const char *valor)
{
    char contenido[256];
    int usado = 0;

    agregar_texto(contenido, sizeof contenido, &usado, "   ", 3, 0);
    agregar_texto(contenido, sizeof contenido, &usado, etiqueta, 27, 0);
    agregar_texto(contenido, sizeof contenido, &usado, "[", 1, 0);
    agregar_texto(contenido, sizeof contenido, &usado, valor, ancho, 0);
    agregar_texto(contenido, sizeof contenido, &usado, "]", 1, 0);
    linea(contenido);
}

static void fila_error(const char *error)
{
    char contenido[256];
    int usado = 0;

    agregar_texto(contenido, sizeof contenido, &usado, "   ", 3, 0);
    agregar_texto(contenido, sizeof contenido, &usado,
                  "Mensaje de error (si hay):", 26, 0);
    agregar_texto(contenido, sizeof contenido, &usado, " ", 1, 0);
    agregar_texto(contenido, sizeof contenido, &usado, error, 28, 0);
    linea(contenido);
}

/* --------------------------- Mensajes --------------------------- */

static void dibujar_parrafo(const char *texto, int fila_inicial)
{
    char linea_texto[128];
    size_t inicio = 0;
    int fila = fila_inicial;

    while (texto[inicio] != '\0' && fila < fila_inicial + 6) {
        size_t fin = inicio;
        size_t ultimo_espacio = inicio;
        int ancho = 0;
        char contenido[128];
        int usado = 0;

        while (texto[fin] != '\0' && ancho < 52) {
            if (texto[fin] == ' ') {
                ultimo_espacio = fin;
            }
            fin++;
            ancho++;
        }
        if (texto[fin] != '\0' && fin > inicio) {
            if (ultimo_espacio > inicio) {
                fin = ultimo_espacio;
            }
        }

        {
            size_t largo = fin - inicio;
            size_t i;

            if (largo >= sizeof linea_texto) {
                largo = sizeof linea_texto - 1;
            }
            for (i = 0; i < largo; i++) {
                linea_texto[i] = texto[inicio + i];
            }
            linea_texto[largo] = '\0';
        }

        agregar_texto(contenido, sizeof contenido, &usado, "   ", 3, 0);
        agregar_texto(contenido, sizeof contenido, &usado, linea_texto, 52, 0);
        linea(contenido);

        while (fin < strlen(texto) && texto[fin] == ' ') {
            fin++;
        }
        inicio = fin;
        fila++;
    }
}

static void tui_alerta(const char *titulo, const char *mensaje)
{
    limpiar();
    borde();
    encabezado(titulo);
    borde();
    linea("");
    dibujar_parrafo(mensaje, 4);
    linea("");
    borde();
    linea(" Presione una tecla para continuar");
    borde();
    _getch();
}

static int tui_confirmar(const char *titulo, const char *pregunta)
{
    int tecla;

    limpiar();
    borde();
    encabezado(titulo);
    borde();
    linea("");
    dibujar_parrafo(pregunta, 4);
    linea("");
    borde();
    linea(" S = si   N = no   Esc = cancelar");
    borde();

    for (;;) {
        tecla = _getch();
        if (tecla == 'S' || tecla == 's') {
            return 1;
        }
        if (tecla == 'N' || tecla == 'n' || tecla == 27) {
            return 0;
        }
    }
}

static int pedir_texto(const char *titulo, const char *etiqueta,
                       char *destino, int maximo)
{
    char copia[128];
    char contenido[256];
    int usado = 0;

    snprintf(copia, sizeof copia, "%s", destino);

    limpiar();
    borde();
    encabezado(titulo);
    borde();
    linea("");
    agregar_texto(contenido, sizeof contenido, &usado, "   ", 3, 0);
    agregar_texto(contenido, sizeof contenido, &usado, etiqueta, 12, 0);
    agregar_texto(contenido, sizeof contenido, &usado, " [", 2, 0);
    agregar_texto(contenido, sizeof contenido, &usado, copia, 30, 0);
    agregar_texto(contenido, sizeof contenido, &usado, "]", 1, 0);
    linea(contenido);
    linea("");
    linea("");
    borde();
    linea(" Enter aceptar   Esc cancelar");
    borde();

    if (!editar_campo(18, 4, 30, maximo, copia)) {
        cursor_visible(0);
        return 0;
    }
    cursor_visible(0);
    snprintf(destino, (size_t)maximo + 1, "%s", copia);
    return 1;
}

/* --------------------------- Menu principal --------------------------- */

static void dibujar_menu(void)
{
    limpiar();
    borde();
    encabezado("SISTEMA DE BIBLIOTECA");
    borde();
    linea("");
    linea("    1) Libros");
    linea("    2) Estudiantes");
    linea("    3) Empleados");
    linea("    4) Prestamos y devoluciones");
    linea("    0) Salir");
    linea("");
    borde();
    linea(" Teclas: 0-4 elegir opcion");
    borde();
}

/* --------------------------- Listas --------------------------- */

static int coincide_libro(const Libro *libro, const char *filtro)
{
    if (filtro[0] == '\0') {
        return 1;
    }
    return texto_contiene(libro->isbn, filtro) ||
           texto_contiene(libro->titulo, filtro);
}

static int dibujar_lista_libros(Biblioteca *b, const char *filtro, int *pagina)
{
    char cabecera[256];
    char disp[24];
    int usado;
    int total = 0;
    int paginas;
    int fila;
    int vistos;
    int i;

    for (i = 0; i < b->libros.cantidad; i++) {
        if (coincide_libro(&b->libros.datos[i], filtro)) {
            total++;
        }
    }
    paginas = (total + FILAS_LISTA - 1) / FILAS_LISTA;
    if (paginas < 1) {
        paginas = 1;
    }
    if (*pagina >= paginas) {
        *pagina = paginas - 1;
    }
    if (*pagina < 0) {
        *pagina = 0;
    }

    limpiar();
    borde();
    encabezado("LIBROS");
    borde();

    usado = 0;
    agregar_texto(cabecera, sizeof cabecera, &usado, " ", 1, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "ISBN", 10, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "Titulo", 16, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "Autor", 12, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "Disp/Total", 10, 0);
    linea(cabecera);

    usado = 0;
    agregar_texto(cabecera, sizeof cabecera, &usado, " ", 1, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "----------", 10, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "----------------", 16, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "------------", 12, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "----------", 10, 0);
    linea(cabecera);

    vistos = 0;
    fila = 0;
    for (i = 0; i < b->libros.cantidad && fila < FILAS_LISTA; i++) {
        Libro *libro = &b->libros.datos[i];

        if (!coincide_libro(libro, filtro)) {
            continue;
        }
        if (vistos++ < *pagina * FILAS_LISTA) {
            continue;
        }

        usado = 0;
        agregar_texto(cabecera, sizeof cabecera, &usado, " ", 1, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, libro->isbn, 10, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, libro->titulo, 16, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, libro->autor, 12, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
        snprintf(disp, sizeof disp, "%d/%d", libro->disponibles,
                 libro->ejemplares);
        agregar_texto(cabecera, sizeof cabecera, &usado, disp, 10, 0);
        linea(cabecera);
        fila++;
    }

    if (total == 0) {
        linea("");
        linea(filtro[0] == '\0' ? "   No hay libros registrados."
                                : "   No hay coincidencias.");
        fila += 2;
    }
    while (fila < FILAS_LISTA) {
        linea("");
        fila++;
    }

    borde();
    linea(" A agregar  M modificar  E eliminar  B buscar  0 volver");
    snprintf(cabecera, sizeof cabecera,
             " [ anterior  ] siguiente              Pag. %d/%d", *pagina + 1,
             paginas);
    linea(cabecera);
    borde();

    return paginas;
}

static int coincide_estudiante(const Estudiante *estudiante, const char *filtro)
{
    if (filtro[0] == '\0') {
        return 1;
    }
    return texto_contiene(estudiante->matricula, filtro) ||
           texto_contiene(estudiante->nombre, filtro);
}

static int dibujar_lista_estudiantes(Biblioteca *b, const char *filtro,
                                     int *pagina)
{
    char cabecera[256];
    int usado;
    int total = 0;
    int paginas;
    int fila;
    int vistos;
    int i;

    for (i = 0; i < b->estudiantes.cantidad; i++) {
        if (coincide_estudiante(&b->estudiantes.datos[i], filtro)) {
            total++;
        }
    }
    paginas = (total + FILAS_LISTA - 1) / FILAS_LISTA;
    if (paginas < 1) {
        paginas = 1;
    }
    if (*pagina >= paginas) {
        *pagina = paginas - 1;
    }
    if (*pagina < 0) {
        *pagina = 0;
    }

    limpiar();
    borde();
    encabezado("ESTUDIANTES");
    borde();

    usado = 0;
    agregar_texto(cabecera, sizeof cabecera, &usado, " ", 1, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "Matricula", 10, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "Nombre", 16, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "Carrera", 13, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "Telefono", 12, 0);
    linea(cabecera);

    usado = 0;
    agregar_texto(cabecera, sizeof cabecera, &usado, " ", 1, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "----------", 10, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "----------------", 16, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "-------------", 13, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "------------", 12, 0);
    linea(cabecera);

    vistos = 0;
    fila = 0;
    for (i = 0; i < b->estudiantes.cantidad && fila < FILAS_LISTA; i++) {
        Estudiante *estudiante = &b->estudiantes.datos[i];

        if (!coincide_estudiante(estudiante, filtro)) {
            continue;
        }
        if (vistos++ < *pagina * FILAS_LISTA) {
            continue;
        }

        usado = 0;
        agregar_texto(cabecera, sizeof cabecera, &usado, " ", 1, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, estudiante->matricula,
                      10, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, estudiante->nombre, 16,
                      0);
        agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, estudiante->carrera, 13,
                      0);
        agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, estudiante->telefono,
                      12, 0);
        linea(cabecera);
        fila++;
    }

    if (total == 0) {
        linea("");
        linea(filtro[0] == '\0' ? "   No hay estudiantes registrados."
                                : "   No hay coincidencias.");
        fila += 2;
    }
    while (fila < FILAS_LISTA) {
        linea("");
        fila++;
    }

    borde();
    linea(" A agregar  M modificar  E eliminar  B buscar  0 volver");
    snprintf(cabecera, sizeof cabecera,
             " [ anterior  ] siguiente              Pag. %d/%d", *pagina + 1,
             paginas);
    linea(cabecera);
    borde();

    return paginas;
}

static int coincide_empleado(const Empleado *empleado, const char *filtro)
{
    if (filtro[0] == '\0') {
        return 1;
    }
    return texto_contiene(empleado->codigo, filtro) ||
           texto_contiene(empleado->nombre, filtro);
}

static int dibujar_lista_empleados(Biblioteca *b, const char *filtro,
                                   int *pagina)
{
    char cabecera[256];
    int usado;
    int total = 0;
    int paginas;
    int fila;
    int vistos;
    int i;

    for (i = 0; i < b->empleados.cantidad; i++) {
        if (coincide_empleado(&b->empleados.datos[i], filtro)) {
            total++;
        }
    }
    paginas = (total + FILAS_LISTA - 1) / FILAS_LISTA;
    if (paginas < 1) {
        paginas = 1;
    }
    if (*pagina >= paginas) {
        *pagina = paginas - 1;
    }
    if (*pagina < 0) {
        *pagina = 0;
    }

    limpiar();
    borde();
    encabezado("EMPLEADOS");
    borde();

    usado = 0;
    agregar_texto(cabecera, sizeof cabecera, &usado, " ", 1, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "Codigo", 7, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "Nombre", 18, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "Cargo", 14, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "Telefono", 12, 0);
    linea(cabecera);

    usado = 0;
    agregar_texto(cabecera, sizeof cabecera, &usado, " ", 1, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "-------", 7, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "------------------", 18, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "--------------", 14, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "------------", 12, 0);
    linea(cabecera);

    vistos = 0;
    fila = 0;
    for (i = 0; i < b->empleados.cantidad && fila < FILAS_LISTA; i++) {
        Empleado *empleado = &b->empleados.datos[i];

        if (!coincide_empleado(empleado, filtro)) {
            continue;
        }
        if (vistos++ < *pagina * FILAS_LISTA) {
            continue;
        }

        usado = 0;
        agregar_texto(cabecera, sizeof cabecera, &usado, " ", 1, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, empleado->codigo, 7, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, empleado->nombre, 18, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, empleado->cargo, 14, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, empleado->telefono, 12,
                      0);
        linea(cabecera);
        fila++;
    }

    if (total == 0) {
        linea("");
        linea(filtro[0] == '\0' ? "   No hay empleados registrados."
                                : "   No hay coincidencias.");
        fila += 2;
    }
    while (fila < FILAS_LISTA) {
        linea("");
        fila++;
    }

    borde();
    linea(" A agregar  M modificar  E eliminar  B buscar  0 volver");
    snprintf(cabecera, sizeof cabecera,
             " [ anterior  ] siguiente              Pag. %d/%d", *pagina + 1,
             paginas);
    linea(cabecera);
    borde();

    return paginas;
}

/* --------------------------- Prestamos --------------------------- */

static int prestamo_visible(const Prestamo *p, int solo_vencidos, Fecha hoy)
{
    if (!solo_vencidos) {
        return 1;
    }
    return !p->devuelto && fecha_comparar(hoy, p->limite) > 0;
}

static int dibujar_lista_prestamos(Biblioteca *b, int solo_vencidos,
                                   int *pagina)
{
    char cabecera[256];
    char estado[16];
    char fecha_prestamo[16];
    char fecha_limite[16];
    char libro[64];
    char estudiante[64];
    char marca[8];
    Fecha hoy = fecha_actual();
    int usado;
    int total = 0;
    int paginas;
    int fila;
    int vistos;
    int i;
    int hay_eliminados = 0;

    for (i = 0; i < b->prestamos.cantidad; i++) {
        if (prestamo_visible(&b->prestamos.datos[i], solo_vencidos, hoy)) {
            total++;
        }
    }
    paginas = (total + FILAS_LISTA - 1) / FILAS_LISTA;
    if (paginas < 1) {
        paginas = 1;
    }
    if (*pagina >= paginas) {
        *pagina = paginas - 1;
    }
    if (*pagina < 0) {
        *pagina = 0;
    }

    limpiar();
    borde();
    encabezado("PRESTAMOS Y DEVOLUCIONES");
    borde();

    usado = 0;
    agregar_texto(cabecera, sizeof cabecera, &usado, " ", 1, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "ID", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "Estudiante", 10, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "Libro", 10, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "Prestado", 10, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "Limite", 7, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "Estado", 8, 0);
    linea(cabecera);

    usado = 0;
    agregar_texto(cabecera, sizeof cabecera, &usado, " ", 1, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "--", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "----------", 10, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "----------", 10, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "----------", 10, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "-------", 7, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
    agregar_texto(cabecera, sizeof cabecera, &usado, "--------", 8, 0);
    linea(cabecera);

    vistos = 0;
    fila = 0;
    for (i = 0; i < b->prestamos.cantidad && fila < FILAS_LISTA; i++) {
        Prestamo *p = &b->prestamos.datos[i];
        int indice_libro;
        int indice_estudiante;
        int indice_empleado;

        if (!prestamo_visible(p, solo_vencidos, hoy)) {
            continue;
        }
        if (vistos++ < *pagina * FILAS_LISTA) {
            continue;
        }

        indice_libro = libros_indice_isbn(&b->libros, p->isbn);
        indice_estudiante =
            estudiantes_indice_matricula(&b->estudiantes, p->matricula);
        indice_empleado =
            empleados_indice_codigo(&b->empleados, p->codigo_empleado);

        if (indice_libro >= 0) {
            snprintf(libro, sizeof libro, "%s",
                     b->libros.datos[indice_libro].titulo);
        } else {
            snprintf(libro, sizeof libro, "%.9s*", p->isbn);
            hay_eliminados = 1;
        }
        if (indice_estudiante >= 0) {
            snprintf(estudiante, sizeof estudiante, "%s", p->matricula);
        } else {
            snprintf(estudiante, sizeof estudiante, "%.9s*", p->matricula);
            hay_eliminados = 1;
        }
        if (indice_empleado < 0) {
            hay_eliminados = 1;
        }

        snprintf(marca, sizeof marca, "%d", p->id);
        fecha_a_texto(p->prestamo, fecha_prestamo, (int)sizeof fecha_prestamo);
        snprintf(fecha_limite, sizeof fecha_limite, "%02d-%02d", p->limite.mes,
                 p->limite.dia);
        snprintf(estado, sizeof estado, "%s", prestamo_estado(p, hoy));

        usado = 0;
        agregar_texto(cabecera, sizeof cabecera, &usado, " ", 1, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, marca, 2, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, estudiante, 10, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, libro, 10, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, fecha_prestamo, 10, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, fecha_limite, 7, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, "  ", 2, 0);
        agregar_texto(cabecera, sizeof cabecera, &usado, estado, 8, 0);
        linea(cabecera);
        fila++;
    }

    if (total == 0) {
        linea("");
        linea(solo_vencidos ? "   No hay prestamos vencidos."
                            : "   No hay prestamos registrados.");
        fila += 2;
    }
    while (fila < FILAS_LISTA) {
        linea("");
        fila++;
    }

    borde();
    if (solo_vencidos) {
        linea(" N nuevo prestamo  D devolver  V ver todos  0 volver");
    } else {
        linea(" N nuevo prestamo  D devolver  V ver vencidos  0 volver");
    }
    if (hay_eliminados) {
        snprintf(cabecera, sizeof cabecera,
                 " [ anterior  ] siguiente  Pag. %d/%d  * eliminado",
                 *pagina + 1, paginas);
    } else {
        snprintf(cabecera, sizeof cabecera,
                 " [ anterior  ] siguiente              Pag. %d/%d",
                 *pagina + 1, paginas);
    }
    linea(cabecera);
    borde();

    return paginas;
}

/* --------------------------- Formularios --------------------------- */

static int guardar_biblioteca(Biblioteca *b)
{
    char error[256];

    if (json_guardar(b, RUTA_JSON, error, (int)sizeof error)) {
        return 1;
    }
    tui_alerta("GUARDAR", error);
    return 0;
}

static void dibujar_formulario_libro(int nuevo, const char *isbn,
                                     const char *titulo, const char *autor,
                                     const char *ejemplares, const char *error,
                                     int guardando)
{
    limpiar();
    borde();
    encabezado(nuevo ? "AGREGAR LIBRO" : "MODIFICAR LIBRO");
    borde();
    linea("");
    fila_campo("ISBN:", 14, isbn);
    fila_campo("Titulo:", 30, titulo);
    fila_campo("Autor:", 30, autor);
    fila_campo("Ejemplares:", 3, ejemplares);
    linea("");
    if (guardando) {
        linea("   Guardar? (S/N)");
    } else {
        fila_error(error);
    }
    borde();
    if (guardando) {
        linea(" S = guardar   N = cancelar   Esc = cancelar");
    } else {
        linea(" Enter siguiente campo   Esc cancelar");
    }
    borde();
}

static void pantalla_formulario_libro(Biblioteca *b, int indice)
{
    char isbn[MAX_ISBN + 1] = "";
    char titulo[MAX_TITULO + 1] = "";
    char autor[MAX_AUTOR + 1] = "";
    char ejemplares[8] = "";
    char error[160] = "";
    int nuevo = indice < 0;
    int tecla;

    if (!nuevo) {
        Libro *libro = &b->libros.datos[indice];

        snprintf(isbn, sizeof isbn, "%s", libro->isbn);
        snprintf(titulo, sizeof titulo, "%s", libro->titulo);
        snprintf(autor, sizeof autor, "%s", libro->autor);
        snprintf(ejemplares, sizeof ejemplares, "%d", libro->ejemplares);
    }

    for (;;) {
        dibujar_formulario_libro(nuevo, isbn, titulo, autor, ejemplares,
                                 error, 0);

        if (nuevo) {
            if (!editar_campo(18, 4, 14, MAX_ISBN, isbn)) {
                cursor_visible(0);
                return;
            }
        }
        if (!editar_campo(18, 5, 30, MAX_TITULO, titulo) ||
            !editar_campo(18, 6, 30, MAX_AUTOR, autor) ||
            !editar_campo(18, 7, 3, 4, ejemplares)) {
            cursor_visible(0);
            return;
        }
        cursor_visible(0);

        dibujar_formulario_libro(nuevo, isbn, titulo, autor, ejemplares, error,
                                 1);
        for (;;) {
            tecla = _getch();
            if (tecla == 'S' || tecla == 's') {
                break;
            }
            if (tecla == 'N' || tecla == 'n' || tecla == 27) {
                return;
            }
        }

        recortar(isbn);
        recortar(titulo);
        recortar(autor);
        recortar(ejemplares);

        {
            int cantidad;
            int resultado;

            if (!validar_entero(ejemplares, 1, 9999, &cantidad)) {
                snprintf(error, sizeof error,
                         "Ejemplares debe ser un entero entre 1 y 9999.");
                continue;
            }
            if (nuevo) {
                resultado = libros_agregar(b, isbn, titulo, autor, cantidad,
                                           error, (int)sizeof error);
            } else {
                resultado = libros_modificar(b, indice, titulo, autor, cantidad,
                                             error, (int)sizeof error);
            }
            if (!resultado) {
                continue;
            }
        }

        guardar_biblioteca(b);
        return;
    }
}

static void dibujar_formulario_estudiante(int nuevo, const char *matricula,
                                          const char *nombre,
                                          const char *carrera,
                                          const char *telefono,
                                          const char *error, int guardando)
{
    limpiar();
    borde();
    encabezado(nuevo ? "AGREGAR ESTUDIANTE" : "MODIFICAR ESTUDIANTE");
    borde();
    linea("");
    fila_campo("Matricula:", 12, matricula);
    fila_campo("Nombre:", 30, nombre);
    fila_campo("Carrera:", 30, carrera);
    fila_campo("Telefono:", 20, telefono);
    linea("");
    if (guardando) {
        linea("   Guardar? (S/N)");
    } else {
        fila_error(error);
    }
    borde();
    if (guardando) {
        linea(" S = guardar   N = cancelar   Esc = cancelar");
    } else {
        linea(" Enter siguiente campo   Esc cancelar");
    }
    borde();
}

static void pantalla_formulario_estudiante(Biblioteca *b, int indice)
{
    char matricula[MAX_MATRICULA + 1] = "";
    char nombre[MAX_NOMBRE + 1] = "";
    char carrera[MAX_CARRERA + 1] = "";
    char telefono[MAX_TELEFONO + 1] = "";
    char error[160] = "";
    int nuevo = indice < 0;
    int tecla;

    if (!nuevo) {
        Estudiante *estudiante = &b->estudiantes.datos[indice];

        snprintf(matricula, sizeof matricula, "%s", estudiante->matricula);
        snprintf(nombre, sizeof nombre, "%s", estudiante->nombre);
        snprintf(carrera, sizeof carrera, "%s", estudiante->carrera);
        snprintf(telefono, sizeof telefono, "%s", estudiante->telefono);
    }

    for (;;) {
        dibujar_formulario_estudiante(nuevo, matricula, nombre, carrera,
                                      telefono, error, 0);

        if (nuevo) {
            if (!editar_campo(18, 4, 12, MAX_MATRICULA, matricula)) {
                cursor_visible(0);
                return;
            }
        }
        if (!editar_campo(18, 5, 30, MAX_NOMBRE, nombre) ||
            !editar_campo(18, 6, 30, MAX_CARRERA, carrera) ||
            !editar_campo(18, 7, 20, MAX_TELEFONO, telefono)) {
            cursor_visible(0);
            return;
        }
        cursor_visible(0);

        dibujar_formulario_estudiante(nuevo, matricula, nombre, carrera,
                                      telefono, error, 1);
        for (;;) {
            tecla = _getch();
            if (tecla == 'S' || tecla == 's') {
                break;
            }
            if (tecla == 'N' || tecla == 'n' || tecla == 27) {
                return;
            }
        }

        recortar(matricula);
        recortar(nombre);
        recortar(carrera);
        recortar(telefono);

        if (nuevo) {
            if (!estudiantes_agregar(b, matricula, nombre, carrera, telefono,
                                     error, (int)sizeof error)) {
                continue;
            }
        } else {
            if (!estudiantes_modificar(b, indice, nombre, carrera, telefono,
                                       error, (int)sizeof error)) {
                continue;
            }
        }

        guardar_biblioteca(b);
        return;
    }
}

static void dibujar_formulario_empleado(int nuevo, const char *codigo,
                                        const char *nombre, const char *cargo,
                                        const char *telefono,
                                        const char *error, int guardando)
{
    limpiar();
    borde();
    encabezado(nuevo ? "AGREGAR EMPLEADO" : "MODIFICAR EMPLEADO");
    borde();
    linea("");
    fila_campo("Codigo:", 12, codigo);
    fila_campo("Nombre:", 30, nombre);
    fila_campo("Cargo:", 30, cargo);
    fila_campo("Telefono:", 20, telefono);
    linea("");
    if (guardando) {
        linea("   Guardar? (S/N)");
    } else {
        fila_error(error);
    }
    borde();
    if (guardando) {
        linea(" S = guardar   N = cancelar   Esc = cancelar");
    } else {
        linea(" Enter siguiente campo   Esc cancelar");
    }
    borde();
}

static void pantalla_formulario_empleado(Biblioteca *b, int indice)
{
    char codigo[MAX_CODIGO + 1] = "";
    char nombre[MAX_NOMBRE + 1] = "";
    char cargo[MAX_CARGO + 1] = "";
    char telefono[MAX_TELEFONO + 1] = "";
    char error[160] = "";
    int nuevo = indice < 0;
    int tecla;

    if (!nuevo) {
        Empleado *empleado = &b->empleados.datos[indice];

        snprintf(codigo, sizeof codigo, "%s", empleado->codigo);
        snprintf(nombre, sizeof nombre, "%s", empleado->nombre);
        snprintf(cargo, sizeof cargo, "%s", empleado->cargo);
        snprintf(telefono, sizeof telefono, "%s", empleado->telefono);
    }

    for (;;) {
        dibujar_formulario_empleado(nuevo, codigo, nombre, cargo, telefono,
                                    error, 0);

        if (nuevo) {
            if (!editar_campo(18, 4, 12, MAX_CODIGO, codigo)) {
                cursor_visible(0);
                return;
            }
        }
        if (!editar_campo(18, 5, 30, MAX_NOMBRE, nombre) ||
            !editar_campo(18, 6, 30, MAX_CARGO, cargo) ||
            !editar_campo(18, 7, 20, MAX_TELEFONO, telefono)) {
            cursor_visible(0);
            return;
        }
        cursor_visible(0);

        dibujar_formulario_empleado(nuevo, codigo, nombre, cargo, telefono,
                                    error, 1);
        for (;;) {
            tecla = _getch();
            if (tecla == 'S' || tecla == 's') {
                break;
            }
            if (tecla == 'N' || tecla == 'n' || tecla == 27) {
                return;
            }
        }

        recortar(codigo);
        recortar(nombre);
        recortar(cargo);
        recortar(telefono);

        if (nuevo) {
            if (!empleados_agregar(b, codigo, nombre, cargo, telefono, error,
                                   (int)sizeof error)) {
                continue;
            }
        } else {
            if (!empleados_modificar(b, indice, nombre, cargo, telefono, error,
                                     (int)sizeof error)) {
                continue;
            }
        }

        guardar_biblioteca(b);
        return;
    }
}

static void dibujar_formulario_prestamo(const char *matricula, const char *isbn,
                                        const char *codigo,
                                        const char *fecha_prestamo,
                                        const char *fecha_limite,
                                        const char *error, int guardando)
{
    char contenido[256];
    int usado = 0;

    limpiar();
    borde();
    encabezado("NUEVO PRESTAMO");
    borde();
    linea("");
    fila_campo_ancha("Matricula del estudiante:", 12, matricula);
    fila_campo_ancha("ISBN del libro:", 13, isbn);
    fila_campo_ancha("Codigo del empleado:", 12, codigo);
    agregar_texto(contenido, sizeof contenido, &usado, "   ", 3, 0);
    agregar_texto(contenido, sizeof contenido, &usado,
                  "Fecha de prestamo:", 27, 0);
    agregar_texto(contenido, sizeof contenido, &usado, " ", 1, 0);
    agregar_texto(contenido, sizeof contenido, &usado, fecha_prestamo, 10, 0);
    agregar_texto(contenido, sizeof contenido, &usado, " ", 1, 0);
    linea(contenido);

    usado = 0;
    agregar_texto(contenido, sizeof contenido, &usado, "   ", 3, 0);
    agregar_texto(contenido, sizeof contenido, &usado, "Fecha limite:", 27, 0);
    agregar_texto(contenido, sizeof contenido, &usado, " ", 1, 0);
    agregar_texto(contenido, sizeof contenido, &usado, fecha_limite, 10, 0);
    agregar_texto(contenido, sizeof contenido, &usado, " ", 1, 0);
    linea(contenido);

    if (guardando) {
        linea("   Guardar? (S/N)");
    } else {
        fila_error(error);
    }

    borde();
    if (guardando) {
        linea(" S = guardar   N = cancelar   Esc = cancelar");
    } else {
        linea(" Enter siguiente campo   Esc cancelar");
    }
    borde();
}

static void pantalla_formulario_prestamo(Biblioteca *b)
{
    char matricula[MAX_MATRICULA + 1] = "";
    char isbn[MAX_ISBN + 1] = "";
    char codigo[MAX_CODIGO + 1] = "";
    char fecha_prestamo[16];
    char fecha_limite[16];
    char error[160] = "";
    Fecha hoy = fecha_actual();
    Fecha limite = fecha_sumar_dias(hoy, 7);
    int tecla;

    fecha_a_texto(hoy, fecha_prestamo, (int)sizeof fecha_prestamo);
    fecha_a_texto(limite, fecha_limite, (int)sizeof fecha_limite);

    for (;;) {
        dibujar_formulario_prestamo(matricula, isbn, codigo, fecha_prestamo,
                                    fecha_limite, error, 0);

        if (!editar_campo(32, 4, 12, MAX_MATRICULA, matricula) ||
            !editar_campo(32, 5, 13, MAX_ISBN, isbn) ||
            !editar_campo(32, 6, 12, MAX_CODIGO, codigo)) {
            cursor_visible(0);
            return;
        }
        cursor_visible(0);

        dibujar_formulario_prestamo(matricula, isbn, codigo, fecha_prestamo,
                                    fecha_limite, error, 1);
        for (;;) {
            tecla = _getch();
            if (tecla == 'S' || tecla == 's') {
                break;
            }
            if (tecla == 'N' || tecla == 'n' || tecla == 27) {
                return;
            }
        }

        recortar(matricula);
        recortar(isbn);
        recortar(codigo);

        if (!prestamos_crear(b, matricula, isbn, codigo, error,
                             (int)sizeof error)) {
            continue;
        }

        if (guardar_biblioteca(b)) {
            char mensaje[160];

            snprintf(mensaje, sizeof mensaje,
                     "Prestamo registrado. Fecha limite: %s.", fecha_limite);
            tui_alerta("PRESTAMOS", mensaje);
        }
        return;
    }
}

/* --------------------------- Pantallas de area --------------------------- */

static void pantalla_libros(Biblioteca *b)
{
    char filtro[64] = "";
    int pagina = 0;

    for (;;) {
        int paginas = dibujar_lista_libros(b, filtro, &pagina);
        int tecla = _getch();

        if (tecla == '0' || tecla == 27) {
            return;
        }
        if (tecla == '[') {
            if (pagina > 0) {
                pagina--;
            }
        } else if (tecla == ']') {
            if (pagina + 1 < paginas) {
                pagina++;
            }
        } else if (tecla == 'A' || tecla == 'a') {
            pantalla_formulario_libro(b, -1);
        } else if (tecla == 'B' || tecla == 'b') {
            if (pedir_texto("BUSCAR LIBRO", "Buscar:", filtro, 60)) {
                pagina = 0;
            }
            cursor_visible(0);
        } else if (tecla == 'M' || tecla == 'm') {
            char isbn[MAX_ISBN + 1] = "";
            int indice;

            if (pedir_texto("MODIFICAR LIBRO", "ISBN:", isbn, MAX_ISBN)) {
                indice = libros_indice_isbn(&b->libros, isbn);
                if (indice < 0) {
                    tui_alerta("MODIFICAR LIBRO", "No existe un libro con ese ISBN.");
                } else {
                    pantalla_formulario_libro(b, indice);
                }
            }
            cursor_visible(0);
        } else if (tecla == 'E' || tecla == 'e') {
            char isbn[MAX_ISBN + 1] = "";
            int indice;

            if (pedir_texto("ELIMINAR LIBRO", "ISBN:", isbn, MAX_ISBN)) {
                char pregunta[160];

                indice = libros_indice_isbn(&b->libros, isbn);
                if (indice < 0) {
                    tui_alerta("ELIMINAR LIBRO",
                               "No existe un libro con ese ISBN.");
                } else {
                    snprintf(pregunta, sizeof pregunta,
                             "Eliminar el libro %s?", isbn);
                    if (tui_confirmar("ELIMINAR LIBRO", pregunta)) {
                        char error[160];

                        if (libros_eliminar(b, indice, error,
                                            (int)sizeof error)) {
                            guardar_biblioteca(b);
                        } else {
                            tui_alerta("ELIMINAR LIBRO", error);
                        }
                    }
                }
            }
            cursor_visible(0);
        }
    }
}

static void pantalla_estudiantes(Biblioteca *b)
{
    char filtro[64] = "";
    int pagina = 0;

    for (;;) {
        int paginas = dibujar_lista_estudiantes(b, filtro, &pagina);
        int tecla = _getch();

        if (tecla == '0' || tecla == 27) {
            return;
        }
        if (tecla == '[') {
            if (pagina > 0) {
                pagina--;
            }
        } else if (tecla == ']') {
            if (pagina + 1 < paginas) {
                pagina++;
            }
        } else if (tecla == 'A' || tecla == 'a') {
            pantalla_formulario_estudiante(b, -1);
        } else if (tecla == 'B' || tecla == 'b') {
            if (pedir_texto("BUSCAR ESTUDIANTE", "Buscar:", filtro, 60)) {
                pagina = 0;
            }
            cursor_visible(0);
        } else if (tecla == 'M' || tecla == 'm') {
            char matricula[MAX_MATRICULA + 1] = "";
            int indice;

            if (pedir_texto("MODIFICAR ESTUDIANTE", "Matricula:", matricula,
                            MAX_MATRICULA)) {
                indice = estudiantes_indice_matricula(&b->estudiantes,
                                                      matricula);
                if (indice < 0) {
                    tui_alerta("MODIFICAR ESTUDIANTE",
                               "No existe un estudiante con esa matricula.");
                } else {
                    pantalla_formulario_estudiante(b, indice);
                }
            }
            cursor_visible(0);
        } else if (tecla == 'E' || tecla == 'e') {
            char matricula[MAX_MATRICULA + 1] = "";
            int indice;

            if (pedir_texto("ELIMINAR ESTUDIANTE", "Matricula:", matricula,
                            MAX_MATRICULA)) {
                char pregunta[160];

                indice = estudiantes_indice_matricula(&b->estudiantes,
                                                      matricula);
                if (indice < 0) {
                    tui_alerta("ELIMINAR ESTUDIANTE",
                               "No existe un estudiante con esa matricula.");
                } else {
                    snprintf(pregunta, sizeof pregunta,
                             "Eliminar el estudiante %s?", matricula);
                    if (tui_confirmar("ELIMINAR ESTUDIANTE", pregunta)) {
                        char error[160];

                        if (estudiantes_eliminar(b, indice, error,
                                                 (int)sizeof error)) {
                            guardar_biblioteca(b);
                        } else {
                            tui_alerta("ELIMINAR ESTUDIANTE", error);
                        }
                    }
                }
            }
            cursor_visible(0);
        }
    }
}

static void pantalla_empleados(Biblioteca *b)
{
    char filtro[64] = "";
    int pagina = 0;

    for (;;) {
        int paginas = dibujar_lista_empleados(b, filtro, &pagina);
        int tecla = _getch();

        if (tecla == '0' || tecla == 27) {
            return;
        }
        if (tecla == '[') {
            if (pagina > 0) {
                pagina--;
            }
        } else if (tecla == ']') {
            if (pagina + 1 < paginas) {
                pagina++;
            }
        } else if (tecla == 'A' || tecla == 'a') {
            pantalla_formulario_empleado(b, -1);
        } else if (tecla == 'B' || tecla == 'b') {
            if (pedir_texto("BUSCAR EMPLEADO", "Buscar:", filtro, 60)) {
                pagina = 0;
            }
            cursor_visible(0);
        } else if (tecla == 'M' || tecla == 'm') {
            char codigo[MAX_CODIGO + 1] = "";
            int indice;

            if (pedir_texto("MODIFICAR EMPLEADO", "Codigo:", codigo,
                            MAX_CODIGO)) {
                indice = empleados_indice_codigo(&b->empleados, codigo);
                if (indice < 0) {
                    tui_alerta("MODIFICAR EMPLEADO",
                               "No existe un empleado con ese codigo.");
                } else {
                    pantalla_formulario_empleado(b, indice);
                }
            }
            cursor_visible(0);
        } else if (tecla == 'E' || tecla == 'e') {
            char codigo[MAX_CODIGO + 1] = "";
            int indice;

            if (pedir_texto("ELIMINAR EMPLEADO", "Codigo:", codigo,
                            MAX_CODIGO)) {
                char pregunta[160];

                indice = empleados_indice_codigo(&b->empleados, codigo);
                if (indice < 0) {
                    tui_alerta("ELIMINAR EMPLEADO",
                               "No existe un empleado con ese codigo.");
                } else {
                    snprintf(pregunta, sizeof pregunta,
                             "Eliminar el empleado %s?", codigo);
                    if (tui_confirmar("ELIMINAR EMPLEADO", pregunta)) {
                        char error[160];

                        if (empleados_eliminar(b, indice, error,
                                               (int)sizeof error)) {
                            guardar_biblioteca(b);
                        } else {
                            tui_alerta("ELIMINAR EMPLEADO", error);
                        }
                    }
                }
            }
            cursor_visible(0);
        }
    }
}

static void pantalla_prestamos(Biblioteca *b)
{
    int pagina = 0;
    int solo_vencidos = 0;

    for (;;) {
        int paginas = dibujar_lista_prestamos(b, solo_vencidos, &pagina);
        int tecla = _getch();

        if (tecla == '0' || tecla == 27) {
            return;
        }
        if (tecla == '[') {
            if (pagina > 0) {
                pagina--;
            }
        } else if (tecla == ']') {
            if (pagina + 1 < paginas) {
                pagina++;
            }
        } else if (tecla == 'N' || tecla == 'n') {
            pantalla_formulario_prestamo(b);
            pagina = 0;
        } else if (tecla == 'V' || tecla == 'v') {
            solo_vencidos = !solo_vencidos;
            pagina = 0;
        } else if (tecla == 'D' || tecla == 'd') {
            char texto[16] = "";
            int id;
            char mensaje[160];

            if (pedir_texto("DEVOLVER PRESTAMO", "ID:", texto, 9)) {
                if (!validar_entero(texto, 1, 999999, &id)) {
                    tui_alerta("DEVOLVER PRESTAMO",
                               "El identificador debe ser un entero positivo.");
                } else if (prestamos_devolver(b, id, mensaje,
                                              (int)sizeof mensaje)) {
                    if (guardar_biblioteca(b)) {
                        tui_alerta("DEVOLVER PRESTAMO", mensaje);
                    }
                    pagina = 0;
                } else {
                    tui_alerta("DEVOLVER PRESTAMO", mensaje);
                }
            }
            cursor_visible(0);
        }
    }
}

/* --------------------------- Arranque --------------------------- */

void tui_ejecutar(Biblioteca *b)
{
    cursor_visible(0);
    for (;;) {
        int tecla;

        dibujar_menu();
        tecla = _getch();
        if (tecla == '1') {
            pantalla_libros(b);
        } else if (tecla == '2') {
            pantalla_estudiantes(b);
        } else if (tecla == '3') {
            pantalla_empleados(b);
        } else if (tecla == '4') {
            pantalla_prestamos(b);
        } else if (tecla == '0') {
            cursor_visible(1);
            return;
        }
    }
}
