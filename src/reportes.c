#include <stdio.h>
#include <stdlib.h>
#include "articulos.h"
#include "db.h"
#include "reportes.h"
#include "utilidades.h"

/* Ejecuta una consulta que devuelve un solo numero (conteos y sumas) */
static double consulta_numero(const char *sql)
{
    sqlite3_stmt *consulta = NULL;
    double valor = 0.0;

    if (sqlite3_prepare_v2(db_conexion(), sql, -1, &consulta, NULL) != SQLITE_OK) {
        db_error("generar reporte");
        return 0.0;
    }
    if (sqlite3_step(consulta) == SQLITE_ROW) {
        valor = sqlite3_column_double(consulta, 0);
    }
    sqlite3_finalize(consulta);
    return valor;
}

static void reporte_resumen(void)
{
    printf("\n===== RESUMEN GENERAL DEL INVENTARIO =====\n");
    printf("Articulos registrados:          %.0f\n", consulta_numero("SELECT COUNT(*) FROM articulos;"));
    printf("Unidades en existencia:         %.0f\n", consulta_numero("SELECT COALESCE(SUM(cantidad), 0) FROM articulos;"));
    printf("Valor total del inventario:     RD$ %.2f\n", consulta_numero("SELECT COALESCE(SUM(cantidad * precio), 0) FROM articulos;"));
    printf("Articulos bajo el minimo:       %.0f\n", consulta_numero("SELECT COUNT(*) FROM articulos WHERE cantidad < minimo;"));
    printf("Articulos agotados:             %.0f\n", consulta_numero("SELECT COUNT(*) FROM articulos WHERE cantidad = 0;"));
    printf("Movimientos de entrada:         %.0f\n", consulta_numero("SELECT COUNT(*) FROM movimientos WHERE tipo = 'ENTRADA';"));
    printf("Movimientos de salida:          %.0f\n", consulta_numero("SELECT COUNT(*) FROM movimientos WHERE tipo = 'SALIDA';"));
    printf("Unidades retiradas (salidas):   %.0f\n", consulta_numero("SELECT COALESCE(SUM(cantidad), 0) FROM movimientos WHERE tipo = 'SALIDA';"));

    const char *sql =
        "SELECT categoria, COUNT(*), SUM(cantidad), SUM(cantidad * precio) "
        "FROM articulos GROUP BY categoria ORDER BY categoria;";
    sqlite3_stmt *consulta = NULL;

    if (sqlite3_prepare_v2(db_conexion(), sql, -1, &consulta, NULL) != SQLITE_OK) {
        db_error("reporte por categoria");
        return;
    }

    printf("\n%-20s %10s %10s %16s\n", "CATEGORIA", "ARTICULOS", "UNIDADES", "VALOR (RD$)");
    for (int i = 0; i < 60; i++) {
        putchar('-');
    }
    putchar('\n');
    while (sqlite3_step(consulta) == SQLITE_ROW) {
        printf("%-20.20s %10d %10d %16.2f\n",
               sqlite3_column_text(consulta, 0), sqlite3_column_int(consulta, 1),
               sqlite3_column_int(consulta, 2), sqlite3_column_double(consulta, 3));
    }
    sqlite3_finalize(consulta);
}

static void reporte_valorizado(void)
{
    int total;
    Articulo *lista = articulo_cargar_todos(&total);

    if (lista == NULL) {
        printf("\nNo hay articulos registrados.\n");
        return;
    }

    double valor_total = 0.0;

    printf("\n%-10s %-30s %8s %12s %14s\n", "CODIGO", "NOMBRE", "CANT.", "PRECIO", "SUBTOTAL");
    for (int i = 0; i < 78; i++) {
        putchar('-');
    }
    putchar('\n');

    for (const Articulo *p = lista; p < lista + total; p++) {
        double subtotal = p->cantidad * p->precio;
        valor_total += subtotal;
        printf("%-10.10s %-30.30s %8d %12.2f %14.2f\n",
               p->codigo, p->nombre, p->cantidad, p->precio, subtotal);
    }
    printf("%-10s %-30s %8s %12s %14.2f\n", "", "VALOR TOTAL (RD$)", "", "", valor_total);

    free(lista);
}

void menu_reportes(void)
{
    int opcion;

    do {
        printf("\n--- REPORTES ---\n");
        printf(" 1. Resumen general del inventario\n");
        printf(" 2. Inventario valorizado\n");
        printf(" 0. Volver\n");
        opcion = leer_entero("Opcion: ", 0, 2);

        if (opcion == 1) {
            reporte_resumen();
        } else if (opcion == 2) {
            reporte_valorizado();
        }
        if (opcion != 0) {
            pausar();
        }
    } while (opcion != 0);
}
