#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "articulos.h"
#include "clasificacion.h"
#include "utilidades.h"

/* Puntero a funcion: cada criterio de orden es una funcion de comparacion
 * que devuelve negativo, cero o positivo (igual que strcmp). */
typedef int (*Comparador)(const Articulo *, const Articulo *);

static int comparar_texto(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0' &&
           tolower((unsigned char)*a) == tolower((unsigned char)*b)) {
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

static int por_nombre(const Articulo *a, const Articulo *b)
{
    return comparar_texto(a->nombre, b->nombre);
}

static int por_categoria(const Articulo *a, const Articulo *b)
{
    int resultado = comparar_texto(a->categoria, b->categoria);
    return (resultado != 0) ? resultado : comparar_texto(a->nombre, b->nombre);
}

static int por_cantidad(const Articulo *a, const Articulo *b)
{
    return (a->cantidad > b->cantidad) - (a->cantidad < b->cantidad);
}

/* Ordenamiento por insercion (estable) usando aritmetica de punteros */
static void ordenar_insercion(Articulo *lista, int total, Comparador comparar, int descendente)
{
    for (int i = 1; i < total; i++) {
        Articulo actual = *(lista + i);
        int j = i - 1;

        while (j >= 0) {
            int resultado = comparar(lista + j, &actual);
            if (descendente) {
                resultado = -resultado;
            }
            if (resultado <= 0) {
                break;
            }
            *(lista + j + 1) = *(lista + j);
            j--;
        }
        *(lista + j + 1) = actual;
    }
}

void menu_clasificacion(void)
{
    int total;
    Articulo *lista = articulo_cargar_todos(&total);

    if (lista == NULL) {
        printf("\nNo hay articulos registrados.\n");
        pausar();
        return;
    }

    printf("\n--- CLASIFICAR ARTICULOS ---\n");
    printf(" 1. Por nombre\n");
    printf(" 2. Por categoria\n");
    printf(" 3. Por cantidad disponible\n");
    printf(" 0. Volver\n");
    int criterio = leer_entero("Criterio: ", 0, 3);

    if (criterio != 0) {
        Comparador comparadores[] = {por_nombre, por_categoria, por_cantidad};

        printf(" 1. Ascendente\n 2. Descendente\n");
        int orden = leer_entero("Orden: ", 1, 2);

        ordenar_insercion(lista, total, comparadores[criterio - 1], orden == 2);
        articulo_imprimir_lista(lista, total);
        pausar();
    }
    free(lista);
}
