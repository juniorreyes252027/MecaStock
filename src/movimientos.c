#include <stdio.h>
#include <string.h>
#include "articulos.h"
#include "db.h"
#include "movimientos.h"
#include "utilidades.h"

#define LIMITE_HISTORIAL 50

/* ---------- Acceso a datos ---------- */

static int insertar_movimiento(int articulo_id, const char *tipo, int cantidad, const char *motivo)
{
    const char *sql = "INSERT INTO movimientos (articulo_id, tipo, cantidad, motivo) VALUES (?, ?, ?, ?);";
    sqlite3_stmt *consulta = NULL;

    if (sqlite3_prepare_v2(db_conexion(), sql, -1, &consulta, NULL) != SQLITE_OK) {
        db_error("insertar movimiento");
        return 0;
    }
    sqlite3_bind_int(consulta, 1, articulo_id);
    sqlite3_bind_text(consulta, 2, tipo, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(consulta, 3, cantidad);
    sqlite3_bind_text(consulta, 4, motivo, -1, SQLITE_TRANSIENT);

    int resultado = sqlite3_step(consulta);
    sqlite3_finalize(consulta);

    if (resultado != SQLITE_DONE) {
        db_error("insertar movimiento");
        return 0;
    }
    return 1;
}

int movimiento_registrar_inicial(int articulo_id, int cantidad)
{
    return insertar_movimiento(articulo_id, "ENTRADA", cantidad, "Existencia inicial");
}

int movimiento_registrar(int articulo_id, const char *tipo, int cantidad, const char *motivo)
{
    int es_salida = (strcmp(tipo, "SALIDA") == 0);

    /* En una salida, la condicion "cantidad >= ?1" impide dejar existencias negativas */
    const char *sql = es_salida
        ? "UPDATE articulos SET cantidad = cantidad - ?1 WHERE id = ?2 AND cantidad >= ?1;"
        : "UPDATE articulos SET cantidad = cantidad + ?1 WHERE id = ?2;";
    sqlite3_stmt *consulta = NULL;

    if (!db_ejecutar("BEGIN;")) {
        return MOV_ERROR;
    }

    if (sqlite3_prepare_v2(db_conexion(), sql, -1, &consulta, NULL) != SQLITE_OK) {
        db_error("actualizar existencias");
        db_ejecutar("ROLLBACK;");
        return MOV_ERROR;
    }
    sqlite3_bind_int(consulta, 1, cantidad);
    sqlite3_bind_int(consulta, 2, articulo_id);

    int resultado = sqlite3_step(consulta);
    sqlite3_finalize(consulta);

    if (resultado != SQLITE_DONE) {
        db_error("actualizar existencias");
        db_ejecutar("ROLLBACK;");
        return MOV_ERROR;
    }
    if (sqlite3_changes(db_conexion()) == 0) {
        db_ejecutar("ROLLBACK;");
        return MOV_INSUFICIENTE;
    }

    if (!insertar_movimiento(articulo_id, tipo, cantidad, motivo)) {
        db_ejecutar("ROLLBACK;");
        return MOV_ERROR;
    }

    return db_ejecutar("COMMIT;") ? MOV_OK : MOV_ERROR;
}

/* ---------- Interfaz ---------- */

static void registrar_movimiento(const char *tipo)
{
    char codigo[TAM_CODIGO];
    char motivo[64];
    Articulo a;

    printf("\n--- Registrar %s ---\n", strcmp(tipo, "ENTRADA") == 0 ? "entrada" : "salida");
    leer_texto_obligatorio("Codigo del articulo: ", codigo, sizeof codigo);
    a_mayusculas(codigo);

    int resultado = articulo_buscar_codigo(codigo, &a);
    if (resultado == 0) {
        printf("No existe un articulo con el codigo %s.\n", codigo);
    }
    if (resultado <= 0) {
        return;
    }

    printf("Articulo: %s (existencias actuales: %d)\n", a.nombre, a.cantidad);
    int cantidad = leer_entero("Cantidad: ", 1, 1000000);
    leer_texto("Motivo (opcional): ", motivo, sizeof motivo);

    switch (movimiento_registrar(a.id, tipo, cantidad, motivo)) {
        case MOV_OK:
            articulo_buscar_codigo(codigo, &a);   /* recarga las nuevas existencias */
            printf("\n%s registrada. Existencias actuales de %s: %d\n",
                   strcmp(tipo, "ENTRADA") == 0 ? "Entrada" : "Salida", a.codigo, a.cantidad);
            if (a.cantidad < a.minimo) {
                printf("ALERTA: %s esta por debajo del nivel minimo (%d).\n", a.codigo, a.minimo);
            }
            break;
        case MOV_INSUFICIENTE:
            printf("\nNo se puede retirar %d unidad(es): solo hay %d disponibles.\n", cantidad, a.cantidad);
            break;
        default:
            printf("\nNo se pudo registrar el movimiento.\n");
            break;
    }
}

void menu_movimientos(void)
{
    int opcion;

    do {
        printf("\n--- ENTRADAS Y SALIDAS ---\n");
        printf(" 1. Registrar entrada (material recibido)\n");
        printf(" 2. Registrar salida (material utilizado o retirado)\n");
        printf(" 0. Volver\n");
        opcion = leer_entero("Opcion: ", 0, 2);

        if (opcion == 1) {
            registrar_movimiento("ENTRADA");
        } else if (opcion == 2) {
            registrar_movimiento("SALIDA");
        }
        if (opcion != 0) {
            pausar();
        }
    } while (opcion != 0);
}

/* articulo_id = 0 muestra los movimientos de todos los articulos */
static void imprimir_historial(int articulo_id, int limite)
{
    const char *sql =
        "SELECT m.fecha, a.codigo, a.nombre, m.tipo, m.cantidad, m.motivo "
        "FROM movimientos m JOIN articulos a ON a.id = m.articulo_id "
        "WHERE (?1 = 0 OR a.id = ?1) "
        "ORDER BY m.id DESC LIMIT ?2;";
    sqlite3_stmt *consulta = NULL;

    if (sqlite3_prepare_v2(db_conexion(), sql, -1, &consulta, NULL) != SQLITE_OK) {
        db_error("consultar historial");
        return;
    }
    sqlite3_bind_int(consulta, 1, articulo_id);
    sqlite3_bind_int(consulta, 2, limite);

    printf("\n%-19s %-10s %-26s %-8s %6s  %s\n", "FECHA", "CODIGO", "NOMBRE", "TIPO", "CANT.", "MOTIVO");
    for (int i = 0; i < 95; i++) {
        putchar('-');
    }
    putchar('\n');

    int total = 0;
    while (sqlite3_step(consulta) == SQLITE_ROW) {
        printf("%-19s %-10.10s %-26.26s %-8s %6d  %s\n",
               sqlite3_column_text(consulta, 0), sqlite3_column_text(consulta, 1),
               sqlite3_column_text(consulta, 2), sqlite3_column_text(consulta, 3),
               sqlite3_column_int(consulta, 4), sqlite3_column_text(consulta, 5));
        total++;
    }
    sqlite3_finalize(consulta);

    if (total == 0) {
        printf("No hay movimientos registrados.\n");
    } else {
        printf("\nSe muestran los ultimos %d movimiento(s) como maximo.\n", limite);
    }
}

void menu_historial(void)
{
    int opcion;

    do {
        printf("\n--- HISTORIAL DE MOVIMIENTOS ---\n");
        printf(" 1. Ultimos movimientos (todos los articulos)\n");
        printf(" 2. Movimientos de un articulo\n");
        printf(" 0. Volver\n");
        opcion = leer_entero("Opcion: ", 0, 2);

        if (opcion == 1) {
            imprimir_historial(0, LIMITE_HISTORIAL);
        } else if (opcion == 2) {
            char codigo[TAM_CODIGO];
            Articulo a;

            leer_texto_obligatorio("Codigo del articulo: ", codigo, sizeof codigo);
            a_mayusculas(codigo);

            int resultado = articulo_buscar_codigo(codigo, &a);
            if (resultado == 0) {
                printf("No existe un articulo con el codigo %s.\n", codigo);
            } else if (resultado > 0) {
                imprimir_historial(a.id, LIMITE_HISTORIAL);
            }
        }
        if (opcion != 0) {
            pausar();
        }
    } while (opcion != 0);
}
