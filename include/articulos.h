#ifndef ARTICULOS_H
#define ARTICULOS_H

#define TAM_CODIGO     16
#define TAM_NOMBRE     64
#define TAM_CATEGORIA  32
#define TAM_UBICACION  32
#define TAM_ESTADO     16

typedef struct {
    int    id;
    char   codigo[TAM_CODIGO];
    char   nombre[TAM_NOMBRE];
    char   categoria[TAM_CATEGORIA];
    int    cantidad;
    int    minimo;
    char   ubicacion[TAM_UBICACION];
    double precio;
    char   estado[TAM_ESTADO];
} Articulo;

/* Acceso a datos */
int  articulo_insertar(const Articulo *a);                    /* id nuevo, o -1 si falla */
int  articulo_buscar_codigo(const char *codigo, Articulo *salida); /* 1 existe, 0 no existe, -1 error */
int  articulo_actualizar(const Articulo *a);                  /* 1 si se actualizo, 0 si no */
int  articulo_eliminar(int id);                               /* 1 si se elimino, 0 si no */
Articulo *articulo_cargar_todos(int *total);                  /* arreglo dinamico: liberar con free() */

/* Presentacion */
void articulo_imprimir_encabezado(void);
void articulo_imprimir(const Articulo *a);
void articulo_imprimir_lista(const Articulo *lista, int total);

/* Menu del modulo */
void menu_articulos(void);

#endif
