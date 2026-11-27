CC = gcc
CFLAGS = -std=c11 -Wall -Wextra
RM = rm -f

OBJETOS = src/main.o src/clientes.o src/prestamos.o src/reportes.o src/datos.o src/util.o

all: prestamos.exe

prestamos.exe: $(OBJETOS)
	$(CC) $(CFLAGS) -o $@ $(OBJETOS)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	$(RM) $(OBJETOS) prestamos.exe

.PHONY: all clean
