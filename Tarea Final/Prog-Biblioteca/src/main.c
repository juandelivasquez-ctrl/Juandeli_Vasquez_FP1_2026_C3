#include <conio.h>
#include <stdio.h>
#include <stdlib.h>

#include "json.h"
#include "modelo.h"
#include "tui.h"

int main(void)
{
    Biblioteca b;
    char error[256];
    int resultado;

    tui_configurar();
    biblioteca_iniciar(&b);

    resultado = json_cargar(&b, RUTA_JSON, error, (int)sizeof error);
    if (resultado == JSON_ERROR) {
        system("cls");
        printf("No se pudo abrir %s.\n\n", RUTA_JSON);
        printf("%s\n\n", error);
        printf("El archivo no se modificara.\n");
        printf("Presione una tecla para salir.");
        _getch();
        biblioteca_liberar(&b);
        return 1;
    }

    tui_ejecutar(&b);
    biblioteca_liberar(&b);
    return 0;
}
