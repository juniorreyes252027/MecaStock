#ifndef DB_H
#define DB_H

#include <sqlite3.h>

/* Abre (o crea) la base de datos y crea las tablas si no existen.
 * Devuelve 1 si todo salio bien, 0 si hubo error. */
int db_abrir(const char *ruta);
void db_cerrar(void);

/* Conexion unica usada por todos los modulos */
sqlite3 *db_conexion(void);

/* Ejecuta una sentencia SQL sin resultados. Devuelve 1 si tuvo exito */
int db_ejecutar(const char *sql);

/* Muestra por stderr el ultimo error de SQLite con un texto de contexto */
void db_error(const char *contexto);

#endif
