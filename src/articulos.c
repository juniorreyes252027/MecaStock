#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "articulos.h"
#include "db.h"
#include "movimientos.h"
#include "utilidades.h"

#define COLUMNAS "id, codigo, nombre, categoria, cantidad, minimo, ubicacion, precio, estado"
#define NUM_ESTADOS 3

static const char *const ESTADOS[NUM_ESTADOS] = {"DISPONIBLE", "EN REPARACION", "DANADO"};

/* ---------- Acceso a datos ---------- */

/* Copia la fila actual de la consulta a la estructura (columnas en el orden de COLUMNAS) */
static void leer_fila(sqlite3_stmt *consulta, Articulo *a)
{
    a->id = sqlite3_column_int(consulta, 0);
    copiar_texto(a->codigo, sizeof a->codigo, sqlite3_column_text(consulta, 1));
    copiar_texto(a->nombre, sizeof a->nombre, sqlite3_column_text(consulta, 2));
    copiar_texto(a->categoria, sizeof a->categoria, sqlite3_column_text(consulta, 3));
    a->cantidad = sqlite3_column_int(consulta, 4);
    a->minimo = sqlite3_column_int(consulta, 5);
    copiar_texto(a->ubicacion, sizeof a->ubicacion, sqlite3_column_text(consulta, 6));
    a->precio = sqlite3_column_double(consulta, 7);
    copiar_texto(a->estado, sizeof a->estado, sqlite3_column_text(consulta, 8));
}

int articulo_insertar(const Articulo *a)
{
    const char *sql =
        "INSERT INTO articulos (codigo, nombre, categoria, cantidad, minimo, ubicacion, precio, estado) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?);";
    sqlite3_stmt *consulta = NULL;

    if (sqlite3_prepare_v2(db_conexion(), sql, -1, &consulta, NULL) != SQLITE_OK) {
        db_error("insertar articulo");
        return -1;
    }

    sqlite3_bind_text(consulta, 1, a->codigo, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(consulta, 2, a->nombre, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(consulta, 3, a->categoria, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(consulta, 4, a->cantidad);
    sqlite3_bind_int(consulta, 5, a->minimo);
    sqlite3_bind_text(consulta, 6, a->ubicacion, -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(consulta, 7, a->precio);
    sqlite3_bind_text(consulta, 8, a->estado, -1, SQLITE_TRANSIENT);

    int resultado = sqlite3_step(consulta);
    sqlite3_finalize(consulta);

    if (resultado != SQLITE_DONE) {
        db_error("insertar articulo");
        return -1;
    }
    return (int)sqlite3_last_insert_rowid(db_conexion());
}

int articulo_buscar_codigo(const char *codigo, Articulo *salida)
{
    const char *sql = "SELECT " COLUMNAS " FROM articulos WHERE codigo = ?;";
    sqlite3_stmt *consulta = NULL;

    if (sqlite3_prepare_v2(db_conexion(), sql, -1, &consulta, NULL) != SQLITE_OK) {
        db_error("buscar articulo");
        return -1;
    }
    sqlite3_bind_text(consulta, 1, codigo, -1, SQLITE_TRANSIENT);

    int resultado = sqlite3_step(consulta);
    int encontrado = 0;
    if (resultado == SQLITE_ROW) {
        leer_fila(consulta, salida);
        encontrado = 1;
    } else if (resultado != SQLITE_DONE) {
        db_error("buscar articulo");
        encontrado = -1;
    }
    sqlite3_finalize(consulta);
    return encontrado;
}

int articulo_actualizar(const Articulo *a)
{
    /* La cantidad no se modifica aqui: solo cambia con entradas y salidas */
    const char *sql =
        "UPDATE articulos SET nombre = ?, categoria = ?, minimo = ?, "
        "ubicacion = ?, precio = ?, estado = ? WHERE id = ?;";
    sqlite3_stmt *consulta = NULL;

    if (sqlite3_prepare_v2(db_conexion(), sql, -1, &consulta, NULL) != SQLITE_OK) {
        db_error("actualizar articulo");
        return 0;
    }

    sqlite3_bind_text(consulta, 1, a->nombre, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(consulta, 2, a->categoria, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(consulta, 3, a->minimo);
    sqlite3_bind_text(consulta, 4, a->ubicacion, -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(consulta, 5, a->precio);
    sqlite3_bind_text(consulta, 6, a->estado, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(consulta, 7, a->id);

    int resultado = sqlite3_step(consulta);
    sqlite3_finalize(consulta);

    if (resultado != SQLITE_DONE) {
        db_error("actualizar articulo");
        return 0;
    }
    return sqlite3_changes(db_conexion()) > 0;
}

int articulo_eliminar(int id)
{
    sqlite3_stmt *consulta = NULL;

    if (sqlite3_prepare_v2(db_conexion(), "DELETE FROM articulos WHERE id = ?;", -1, &consulta, NULL) != SQLITE_OK) {
        db_error("eliminar articulo");
        return 0;
    }
    sqlite3_bind_int(consulta, 1, id);

    int resultado = sqlite3_step(consulta);
    sqlite3_finalize(consulta);

    if (resultado != SQLITE_DONE) {
        db_error("eliminar articulo");
        return 0;
    }
    return sqlite3_changes(db_conexion()) > 0;
}

Articulo *articulo_cargar_todos(int *total)
{
    sqlite3_stmt *consulta = NULL;
    *total = 0;

    /* Primero se cuenta para reservar la memoria exacta */
    if (sqlite3_prepare_v2(db_conexion(), "SELECT COUNT(*) FROM articulos;", -1, &consulta, NULL) != SQLITE_OK) {
        db_error("contar articulos");
        return NULL;
    }
    int cantidad = 0;
    if (sqlite3_step(consulta) == SQLITE_ROW) {
        cantidad = sqlite3_column_int(consulta, 0);
    }
    sqlite3_finalize(consulta);

    if (cantidad == 0) {
        return NULL;
    }

    Articulo *lista = malloc((size_t)cantidad * sizeof *lista);
    if (lista == NULL) {
        fprintf(stderr, "No hay memoria suficiente para cargar los articulos.\n");
        return NULL;
    }

    if (sqlite3_prepare_v2(db_conexion(), "SELECT " COLUMNAS " FROM articulos ORDER BY codigo;", -1, &consulta, NULL) != SQLITE_OK) {
        db_error("cargar articulos");
        free(lista);
        return NULL;
    }

    Articulo *actual = lista;
    while (actual < lista + cantidad && sqlite3_step(consulta) == SQLITE_ROW) {
        leer_fila(consulta, actual);
        actual++;
    }
    sqlite3_finalize(consulta);

    *total = (int)(actual - lista);
    return lista;
}

/* ---------- Presentacion ---------- */

void articulo_imprimir_encabezado(void)
{
    printf("\n%-10s %-28s %-16s %6s %6s %-12s %10s  %-13s\n",
           "CODIGO", "NOMBRE", "CATEGORIA", "CANT.", "MIN.", "UBICACION", "PRECIO", "ESTADO");
    for (int i = 0; i < 108; i++) {
        putchar('-');
    }
    putchar('\n');
}

void articulo_imprimir(const Articulo *a)
{
    printf("%-10.10s %-28.28s %-16.16s %6d %6d %-12.12s %10.2f  %-13s\n",
           a->codigo, a->nombre, a->categoria, a->cantidad, a->minimo,
           a->ubicacion, a->precio, a->estado);
}

void articulo_imprimir_lista(const Articulo *lista, int total)
{
    articulo_imprimir_encabezado();
    for (const Articulo *p = lista; p < lista + total; p++) {
        articulo_imprimir(p);
    }
    printf("\nTotal: %d articulo(s)\n", total);
}

/* ---------- Interfaz del modulo ---------- */

static void elegir_estado(char *destino, size_t tam)
{
    printf("Estado del articulo:\n");
    for (int i = 0; i < NUM_ESTADOS; i++) {
        printf("  %d. %s\n", i + 1, ESTADOS[i]);
    }
    int opcion = leer_entero("Seleccione el estado: ", 1, NUM_ESTADOS);
    snprintf(destino, tam, "%s", ESTADOS[opcion - 1]);
}

static void registrar_articulo(void)
{
    Articulo a;
    Articulo existente;
    memset(&a, 0, sizeof a);

    printf("\n--- Registrar articulo ---\n");

    for (;;) {
        leer_texto_obligatorio("Codigo (max. 15 caracteres): ", a.codigo, sizeof a.codigo);
        a_mayusculas(a.codigo);

        int resultado = articulo_buscar_codigo(a.codigo, &existente);
        if (resultado < 0) {
            return;
        }
        if (resultado == 0) {
            break;
        }
        printf("Ya existe un articulo con el codigo %s.\n", a.codigo);
    }

    leer_texto_obligatorio("Nombre: ", a.nombre, sizeof a.nombre);
    leer_texto_obligatorio("Categoria: ", a.categoria, sizeof a.categoria);
    a.cantidad = leer_entero("Cantidad inicial: ", 0, 1000000);
    a.minimo = leer_entero("Nivel minimo de existencias: ", 0, 1000000);
    leer_texto("Ubicacion (almacen/laboratorio): ", a.ubicacion, sizeof a.ubicacion);
    a.precio = leer_decimal("Precio unitario: ", 0.0, 100000000.0);
    elegir_estado(a.estado, sizeof a.estado);

    int id = articulo_insertar(&a);
    if (id > 0) {
        if (a.cantidad > 0) {
            movimiento_registrar_inicial(id, a.cantidad);
        }
        printf("\nArticulo %s registrado correctamente.\n", a.codigo);
    }
}

/* Pide un valor de texto; si el usuario solo presiona Enter, conserva el actual */
static void actualizar_texto(const char *mensaje, char *destino, size_t tam)
{
    char buffer[128];

    leer_texto(mensaje, buffer, sizeof buffer);
    if (buffer[0] != '\0') {
        snprintf(destino, tam, "%s", buffer);
    }
}

static void modificar_articulo(void)
{
    char codigo[TAM_CODIGO];
    char buffer[128];
    Articulo a;

    leer_texto_obligatorio("Codigo del articulo a modificar: ", codigo, sizeof codigo);
    a_mayusculas(codigo);

    int resultado = articulo_buscar_codigo(codigo, &a);
    if (resultado == 0) {
        printf("No existe un articulo con el codigo %s.\n", codigo);
    }
    if (resultado <= 0) {
        return;
    }

    articulo_imprimir_encabezado();
    articulo_imprimir(&a);
    printf("\nPresione Enter sin escribir nada para conservar el valor actual.\n");
    printf("(El codigo y la cantidad no se editan aqui; la cantidad cambia con entradas y salidas.)\n\n");

    actualizar_texto("Nuevo nombre: ", a.nombre, sizeof a.nombre);
    actualizar_texto("Nueva categoria: ", a.categoria, sizeof a.categoria);
    actualizar_texto("Nueva ubicacion: ", a.ubicacion, sizeof a.ubicacion);

    leer_texto("Nuevo nivel minimo: ", buffer, sizeof buffer);
    if (buffer[0] != '\0' && !convertir_entero(buffer, 0, 1000000, &a.minimo)) {
        printf("Valor invalido, se conserva el nivel minimo actual.\n");
    }

    leer_texto("Nuevo precio unitario: ", buffer, sizeof buffer);
    if (buffer[0] != '\0' && !convertir_decimal(buffer, 0.0, 100000000.0, &a.precio)) {
        printf("Valor invalido, se conserva el precio actual.\n");
    }

    if (confirmar("Cambiar el estado del articulo?")) {
        elegir_estado(a.estado, sizeof a.estado);
    }

    if (articulo_actualizar(&a)) {
        printf("\nArticulo %s actualizado correctamente.\n", a.codigo);
    }
}

static void eliminar_articulo(void)
{
    char codigo[TAM_CODIGO];
    Articulo a;

    leer_texto_obligatorio("Codigo del articulo a eliminar: ", codigo, sizeof codigo);
    a_mayusculas(codigo);

    int resultado = articulo_buscar_codigo(codigo, &a);
    if (resultado == 0) {
        printf("No existe un articulo con el codigo %s.\n", codigo);
    }
    if (resultado <= 0) {
        return;
    }

    articulo_imprimir_encabezado();
    articulo_imprimir(&a);
    printf("\nAtencion: tambien se eliminara el historial de movimientos de este articulo.\n");

    if (!confirmar("Esta seguro de eliminarlo?")) {
        printf("Operacion cancelada.\n");
        return;
    }
    if (articulo_eliminar(a.id)) {
        printf("Articulo %s eliminado.\n", a.codigo);
    }
}

static void listar_articulos(void)
{
    int total;
    Articulo *lista = articulo_cargar_todos(&total);

    if (lista == NULL) {
        printf("\nNo hay articulos registrados.\n");
        return;
    }

    articulo_imprimir_lista(lista, total);
    free(lista);
}

static void consultar_articulo(void)
{
    char codigo[TAM_CODIGO];
    Articulo a;

    leer_texto_obligatorio("Codigo del articulo: ", codigo, sizeof codigo);
    a_mayusculas(codigo);

    int resultado = articulo_buscar_codigo(codigo, &a);
    if (resultado == 0) {
        printf("No existe un articulo con el codigo %s.\n", codigo);
    } else if (resultado > 0) {
        articulo_imprimir_encabezado();
        articulo_imprimir(&a);
    }
}

void menu_articulos(void)
{
    int opcion;

    do {
        printf("\n--- GESTION DE ARTICULOS ---\n");
        printf(" 1. Registrar articulo\n");
        printf(" 2. Listar articulos\n");
        printf(" 3. Consultar articulo por codigo\n");
        printf(" 4. Modificar articulo\n");
        printf(" 5. Eliminar articulo\n");
        printf(" 0. Volver\n");
        opcion = leer_entero("Opcion: ", 0, 5);

        switch (opcion) {
            case 1: registrar_articulo(); break;
            case 2: listar_articulos();   break;
            case 3: consultar_articulo(); break;
            case 4: modificar_articulo(); break;
            case 5: eliminar_articulo();  break;
            default: break;
        }
        if (opcion != 0) {
            pausar();
        }
    } while (opcion != 0);
}
