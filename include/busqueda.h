#ifndef BUSQUEDA_H
#define BUSQUEDA_H

#include "articulos.h"

/* Busqueda binaria por codigo. La lista debe estar ordenada por codigo
 * (articulo_cargar_todos la entrega asi). Devuelve la posicion o -1. */
int buscar_binaria_por_codigo(const Articulo *lista, int total, const char *codigo);

void menu_busqueda(void);

#endif
