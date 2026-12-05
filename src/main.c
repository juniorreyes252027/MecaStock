#include <stdio.h>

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
    printf("Opcion: ");
}

int main(void)
{
    int opcion = -1;

    do {
        mostrar_menu();
        if (scanf("%d", &opcion) != 1) {
            break; /* entrada no numerica o fin de archivo */
        }
        if (opcion >= 1 && opcion <= 7) {
            printf("Modulo en construccion.\n");
        } else if (opcion != 0) {
            printf("Opcion invalida.\n");
        }
    } while (opcion != 0);

    printf("Hasta luego.\n");
    return 0;
}
