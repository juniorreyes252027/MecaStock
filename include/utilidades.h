#ifndef UTILIDADES_H
#define UTILIDADES_H

#include <stddef.h>

/* Lectura de datos desde el teclado (siempre linea completa con fgets) */
void leer_texto(const char *mensaje, char *destino, size_t tam);
void leer_texto_obligatorio(const char *mensaje, char *destino, size_t tam);
int  leer_entero(const char *mensaje, int minimo, int maximo);
double leer_decimal(const char *mensaje, double minimo, double maximo);
int  confirmar(const char *mensaje);
void pausar(void);

/* Conversion segura de texto a numero. Devuelven 1 si fue valido, 0 si no */
int convertir_entero(const char *texto, int minimo, int maximo, int *resultado);
int convertir_decimal(const char *texto, double minimo, double maximo, double *resultado);

/* Manejo de cadenas */
void recortar(char *texto);
void a_mayusculas(char *texto);
int  contiene_ignorando_mayusculas(const char *texto, const char *buscado);
void copiar_texto(char *destino, size_t tam, const unsigned char *origen);

#endif
