#ifndef VALIDACION_H
#define VALIDACION_H

void recortar(char *texto);
int es_vacio(const char *texto);
int validar_texto(const char *texto, int minimo, int maximo,
                  const char *nombre, char *error, int tam);
int validar_isbn(const char *isbn);
int validar_telefono(const char *telefono);
int validar_entero(const char *texto, int minimo, int maximo, int *salida);
int validar_matricula(const char *matricula);
int validar_codigo(const char *codigo);
int textos_iguales(const char *a, const char *b);
int texto_contiene(const char *texto, const char *busqueda);

#endif
