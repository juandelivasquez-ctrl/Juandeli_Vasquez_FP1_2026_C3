CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -g

FUENTES = src/main.c src/modelo.c src/memoria.c src/libros.c src/estudiantes.c \
          src/empleados.c src/prestamos.c src/fechas.c src/validacion.c \
          src/json.c src/tui.c

FUENTES_PRUEBAS = src/pruebas.c src/modelo.c src/memoria.c src/libros.c \
                  src/estudiantes.c src/empleados.c src/prestamos.c \
                  src/fechas.c src/validacion.c src/json.c

all: biblioteca.exe

biblioteca.exe: $(FUENTES)
	$(CC) $(CFLAGS) -o $@ $(FUENTES)

pruebas.exe: $(FUENTES_PRUEBAS)
	$(CC) $(CFLAGS) -DDEBUG_MEM -o $@ $(FUENTES_PRUEBAS)

test: pruebas.exe
	pruebas.exe

clean:
	-cmd /C "del /Q biblioteca.exe pruebas.exe pruebas_tmp*.json src\*.o 2>NUL"
