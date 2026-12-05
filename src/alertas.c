#include <stdio.h>
#include "alertas.h"
#include "articulos.h"
#include "db.h"

void mostrar_alertas(void)
{
    const char *sql =
        "SELECT codigo, nombre, categoria, cantidad, minimo, ubicacion "
        "FROM articulos WHERE cantidad < minimo "
        "ORDER BY (minimo - cantidad) DESC, codigo;";
    sqlite3_stmt *consulta = NULL;

    if (sqlite3_prepare_v2(db_conexion(), sql, -1, &consulta, NULL) != SQLITE_OK) {
        db_error("consultar alertas");
        return;
    }

    int total = 0;
    while (sqlite3_step(consulta) == SQLITE_ROW) {
        if (total == 0) {
            printf("\n%-10s %-28s %-18s %6s %6s %9s  %-12s\n",
                   "CODIGO", "NOMBRE", "CATEGORIA", "CANT.", "MIN.", "FALTANTE", "UBICACION");
            for (int i = 0; i < 98; i++) {
                putchar('-');
            }
            putchar('\n');
        }

        int cantidad = sqlite3_column_int(consulta, 3);
        int minimo = sqlite3_column_int(consulta, 4);
        printf("%-10.10s %-28.28s %-18.18s %6d %6d %9d  %-12.12s\n",
               sqlite3_column_text(consulta, 0), sqlite3_column_text(consulta, 1),
               sqlite3_column_text(consulta, 2), cantidad, minimo, minimo - cantidad,
               sqlite3_column_text(consulta, 5));
        total++;
    }
    sqlite3_finalize(consulta);

    if (total == 0) {
        printf("\nNo hay articulos por debajo de su nivel minimo.\n");
    } else {
        printf("\nArticulos que requieren reposicion: %d\n", total);
    }
}
