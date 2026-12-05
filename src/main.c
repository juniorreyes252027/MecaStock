#include <stdio.h>
#include "utilidades.h"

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
    printf(" 0. Salir\n");
}

int main(void)
{
    int opcion;

    do {
        mostrar_menu();
        opcion = leer_entero("Opcion: ", 0, 7);

        if (opcion != 0) {
            printf("Modulo en construccion.\n");
            pausar();
        }
    } while (opcion != 0);

    printf("Hasta luego.\n");
    return 0;
}
