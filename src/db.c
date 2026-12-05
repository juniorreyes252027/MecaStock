#include <stdio.h>
#include "db.h"

/* Variable global estatica: solo visible dentro de este archivo */
static sqlite3 *conexion = NULL;

static const char *const ESQUEMA =
    "CREATE TABLE IF NOT EXISTS articulos ("
    "  id         INTEGER PRIMARY KEY AUTOINCREMENT,"
    "  codigo     TEXT NOT NULL UNIQUE,"
    "  nombre     TEXT NOT NULL,"
    "  categoria  TEXT NOT NULL,"
    "  cantidad   INTEGER NOT NULL DEFAULT 0 CHECK (cantidad >= 0),"
    "  minimo     INTEGER NOT NULL DEFAULT 0 CHECK (minimo >= 0),"
    "  ubicacion  TEXT NOT NULL DEFAULT '',"
    "  precio     REAL NOT NULL DEFAULT 0 CHECK (precio >= 0),"
    "  estado     TEXT NOT NULL DEFAULT 'DISPONIBLE'"
    ");"
    "CREATE TABLE IF NOT EXISTS movimientos ("
    "  id          INTEGER PRIMARY KEY AUTOINCREMENT,"
    "  articulo_id INTEGER NOT NULL REFERENCES articulos(id) ON DELETE CASCADE,"
    "  tipo        TEXT NOT NULL CHECK (tipo IN ('ENTRADA', 'SALIDA')),"
    "  cantidad    INTEGER NOT NULL CHECK (cantidad > 0),"
    "  fecha       TEXT NOT NULL DEFAULT (datetime('now', 'localtime')),"
    "  motivo      TEXT NOT NULL DEFAULT ''"
    ");";

void db_error(const char *contexto)
{
    fprintf(stderr, "Error de base de datos (%s): %s\n", contexto, sqlite3_errmsg(conexion));
}

int db_ejecutar(const char *sql)
{
    if (sqlite3_exec(conexion, sql, NULL, NULL, NULL) != SQLITE_OK) {
        db_error(sql);
        return 0;
    }
    return 1;
}

int db_abrir(const char *ruta)
{
    if (sqlite3_open(ruta, &conexion) != SQLITE_OK) {
        fprintf(stderr, "No se pudo abrir la base de datos '%s': %s\n",
                ruta, sqlite3_errmsg(conexion));
        sqlite3_close(conexion);
        conexion = NULL;
        return 0;
    }

    /* SQLite no activa las llaves foraneas por defecto */
    if (!db_ejecutar("PRAGMA foreign_keys = ON;") || !db_ejecutar(ESQUEMA)) {
        db_cerrar();
        return 0;
    }
    return 1;
}

void db_cerrar(void)
{
    if (conexion != NULL) {
        sqlite3_close(conexion);
        conexion = NULL;
    }
}

sqlite3 *db_conexion(void)
{
    return conexion;
}
