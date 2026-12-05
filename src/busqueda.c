#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "busqueda.h"
#include "utilidades.h"

int buscar_binaria_por_codigo(const Articulo *lista, int total, const char *codigo)
{
    int bajo = 0;
    int alto = total - 1;

    while (bajo <= alto) {
        int medio = bajo + (alto - bajo) / 2;
        int comparacion = strcmp((lista + medio)->codigo, codigo);

        if (comparacion == 0) {
            return medio;
        }
        if (comparacion < 0) {
            bajo = medio + 1;
        } else {
            alto = medio - 1;
        }
    }
    return -1;
}

static void buscar_por_codigo(const Articulo *lista, int total)
{
    char codigo[TAM_CODIGO];

    leer_texto_obligatorio("Codigo exacto: ", codigo, sizeof codigo);
    a_mayusculas(codigo);

    int posicion = buscar_binaria_por_codigo(lista, total, codigo);
    if (posicion < 0) {
        printf("No se encontro ningun articulo con el codigo %s.\n", codigo);
        return;
    }
    articulo_imprimir_encabezado();
    articulo_imprimir(lista + posicion);
}

/* Busqueda lineal con coincidencia parcial. campo: 1 = nombre, 2 = categoria */
static void buscar_parcial(const Articulo *lista, int total, int campo)
{
    char texto[TAM_NOMBRE];
    int encontrados = 0;

    leer_texto_obligatorio(campo == 1 ? "Texto a buscar en el nombre: "
                                      : "Texto a buscar en la categoria: ",
                           texto, sizeof texto);

    for (const Articulo *p = lista; p < lista + total; p++) {
        const char *objetivo = (campo == 1) ? p->nombre : p->categoria;

        if (contiene_ignorando_mayusculas(objetivo, texto)) {
            if (encontrados == 0) {
                articulo_imprimir_encabezado();
            }
            articulo_imprimir(p);
            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("No se encontraron coincidencias para \"%s\".\n", texto);
    } else {
        printf("\nCoincidencias: %d\n", encontrados);
    }
}

void menu_busqueda(void)
{
    int opcion;

    do {
        printf("\n--- BUSQUEDA DE ARTICULOS ---\n");
        printf(" 1. Por codigo\n");
        printf(" 2. Por nombre\n");
        printf(" 3. Por categoria\n");
        printf(" 0. Volver\n");
        opcion = leer_entero("Opcion: ", 0, 3);

        if (opcion == 0) {
            break;
        }

        int total;
        Articulo *lista = articulo_cargar_todos(&total);
        if (lista == NULL) {
            printf("\nNo hay articulos registrados.\n");
        } else {
            if (opcion == 1) {
                buscar_por_codigo(lista, total);
            } else {
                buscar_parcial(lista, total, opcion - 1);
            }
            free(lista);
        }
        pausar();
    } while (opcion != 0);
}
