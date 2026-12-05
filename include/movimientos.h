#ifndef MOVIMIENTOS_H
#define MOVIMIENTOS_H

#define MOV_OK            1
#define MOV_ERROR         0
#define MOV_INSUFICIENTE -1

/* Registra una ENTRADA o SALIDA y actualiza la cantidad del articulo en una
 * sola transaccion. Devuelve MOV_OK, MOV_ERROR o MOV_INSUFICIENTE. */
int movimiento_registrar(int articulo_id, const char *tipo, int cantidad, const char *motivo);

/* Guarda en el historial la existencia con la que se creo el articulo
 * (no modifica la cantidad, ya viene en el registro). */
int movimiento_registrar_inicial(int articulo_id, int cantidad);

void menu_movimientos(void);   /* entradas y salidas */
void menu_historial(void);     /* consulta del historial */

#endif
