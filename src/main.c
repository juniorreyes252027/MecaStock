#include <stdio.h>
#include <stdlib.h>
#include "alertas.h"
#include "articulos.h"
#include "busqueda.h"
#include "clasificacion.h"
#include "db.h"
#include "ejemplo.h"
#include "movimientos.h"
#include "reportes.h"
#include "utilidades.h"

#define ARCHIVO_DB "mecastock.db"

static void mostrar_menu(void)
{
    printf("\n==============================\n");
    printf("          MECASTOCK\n");
    printf("==============================\n");
    printf(" 1. Gestion de articulos\n");
    printf(" 2. Entradas y salidas\n");
    printf(" 3. Buscar articulos\n");
    printf(" 4. Clasificar articulos\n");
    printf(" 5. Alertas de existencias bajas\n");
    printf(" 6. Historial de movimientos\n");
    printf(" 7. Reportes\n");
    printf(" 8. Cargar datos de ejemplo\n");
    printf(" 0. Salir\n");
}

int main(void)
{
    int opcion;

    if (!db_abrir(ARCHIVO_DB)) {
        return 1;
    }
    atexit(db_cerrar);

    do {
        mostrar_menu();
        opcion = leer_entero("Opcion: ", 0, 8);

        switch (opcion) {
            case 1:
                menu_articulos();
                break;
            case 2:
                menu_movimientos();
                break;
            case 3:
                menu_busqueda();
                break;
            case 4:
                menu_clasificacion();
                break;
            case 5:
                mostrar_alertas();
                pausar();
                break;
            case 6:
                menu_historial();
                break;
            case 7:
                menu_reportes();
                break;
            case 8:
                cargar_datos_ejemplo();
                pausar();
                break;
            default:
                break;
        }
    } while (opcion != 0);

    printf("Hasta luego.\n");
    return 0;
}
