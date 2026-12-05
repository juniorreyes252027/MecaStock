#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utilidades.h"

#define TAM_BUFFER 128

/* Lee una linea de stdin sin el salto de linea. Si la linea es mas larga
 * que el buffer, descarta el resto. Si se cierra la entrada, termina el
 * programa (la base de datos se cierra con atexit en main). */
static void leer_linea(char *destino, size_t tam)
{
    if (fgets(destino, (int)tam, stdin) == NULL) {
        printf("\nEntrada finalizada. Cerrando el programa.\n");
        exit(0);
    }

    size_t largo = strlen(destino);
    if (largo > 0 && destino[largo - 1] == '\n') {
        destino[largo - 1] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
            /* descartar el resto de la linea */
        }
    }
}

void recortar(char *texto)
{
    char *inicio = texto;
    while (isspace((unsigned char)*inicio)) {
        inicio++;
    }

    char *fin = inicio + strlen(inicio);
    while (fin > inicio && isspace((unsigned char)*(fin - 1))) {
        fin--;
    }
    *fin = '\0';

    if (inicio != texto) {
        memmove(texto, inicio, (size_t)(fin - inicio) + 1);
    }
}

void a_mayusculas(char *texto)
{
    for (char *p = texto; *p != '\0'; p++) {
        *p = (char)toupper((unsigned char)*p);
    }
}

int contiene_ignorando_mayusculas(const char *texto, const char *buscado)
{
    size_t n = strlen(buscado);
    if (n == 0) {
        return 1;
    }

    for (; *texto != '\0'; texto++) {
        size_t i = 0;
        while (i < n && texto[i] != '\0' &&
               tolower((unsigned char)texto[i]) == tolower((unsigned char)buscado[i])) {
            i++;
        }
        if (i == n) {
            return 1;
        }
    }
    return 0;
}

void copiar_texto(char *destino, size_t tam, const unsigned char *origen)
{
    if (origen == NULL) {
        destino[0] = '\0';
    } else {
        snprintf(destino, tam, "%s", (const char *)origen);
    }
}

int convertir_entero(const char *texto, int minimo, int maximo, int *resultado)
{
    if (texto[0] == '\0') {
        return 0;
    }

    char *fin;
    errno = 0;
    long valor = strtol(texto, &fin, 10);
    if (errno != 0 || *fin != '\0' || valor < minimo || valor > maximo) {
        return 0;
    }

    *resultado = (int)valor;
    return 1;
}

int convertir_decimal(const char *texto, double minimo, double maximo, double *resultado)
{
    if (texto[0] == '\0') {
        return 0;
    }

    char *fin;
    errno = 0;
    double valor = strtod(texto, &fin);
    if (errno != 0 || *fin != '\0' || valor < minimo || valor > maximo) {
        return 0;
    }

    *resultado = valor;
    return 1;
}

void leer_texto(const char *mensaje, char *destino, size_t tam)
{
    printf("%s", mensaje);
    leer_linea(destino, tam);
    recortar(destino);
}

void leer_texto_obligatorio(const char *mensaje, char *destino, size_t tam)
{
    do {
        leer_texto(mensaje, destino, tam);
        if (destino[0] == '\0') {
            printf("Este campo no puede quedar vacio.\n");
        }
    } while (destino[0] == '\0');
}

int leer_entero(const char *mensaje, int minimo, int maximo)
{
    char buffer[TAM_BUFFER];
    int valor;

    for (;;) {
        leer_texto(mensaje, buffer, sizeof buffer);
        if (convertir_entero(buffer, minimo, maximo, &valor)) {
            return valor;
        }
        printf("Valor invalido. Ingrese un entero entre %d y %d.\n", minimo, maximo);
    }
}

double leer_decimal(const char *mensaje, double minimo, double maximo)
{
    char buffer[TAM_BUFFER];
    double valor;

    for (;;) {
        leer_texto(mensaje, buffer, sizeof buffer);
        if (convertir_decimal(buffer, minimo, maximo, &valor)) {
            return valor;
        }
        printf("Valor invalido. Ingrese un numero entre %.2f y %.2f.\n", minimo, maximo);
    }
}

int confirmar(const char *mensaje)
{
    char buffer[TAM_BUFFER];

    printf("%s (S/N): ", mensaje);
    leer_linea(buffer, sizeof buffer);
    recortar(buffer);
    return buffer[0] == 'S' || buffer[0] == 's';
}

void pausar(void)
{
    char buffer[TAM_BUFFER];

    printf("\nPresione Enter para continuar...");
    leer_linea(buffer, sizeof buffer);
}
