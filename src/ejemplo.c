#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "articulos.h"
#include "db.h"
#include "ejemplo.h"
#include "movimientos.h"

typedef struct {
    const char *codigo;
    const char *nombre;
    const char *categoria;
    int cantidad;
    int minimo;
    const char *ubicacion;
    double precio;
    const char *estado;
} DatosEjemplo;

static const DatosEjemplo MUESTRA[] = {
    {"R-001",  "Resistencia 220 ohm 1/4W",     "Resistencias",      200, 50, "Gaveta A1", 0.50,    "DISPONIBLE"},
    {"R-002",  "Resistencia 10k ohm 1/4W",     "Resistencias",      150, 50, "Gaveta A1", 0.50,    "DISPONIBLE"},
    {"C-001",  "Condensador 100uF 25V",        "Condensadores",      60, 20, "Gaveta A2", 5.00,    "DISPONIBLE"},
    {"T-001",  "Transistor 2N2222",            "Transistores",       40, 15, "Gaveta A3", 8.00,    "DISPONIBLE"},
    {"CB-001", "Cables Dupont M-M (paq. 40)",  "Cables",             25, 10, "Gaveta A4", 120.00,  "DISPONIBLE"},
    {"S-001",  "Sensor ultrasonico HC-SR04",   "Sensores",            8, 10, "Estante B1", 150.00,  "DISPONIBLE"},
    {"S-002",  "Sensor de temperatura LM35",   "Sensores",           12,  5, "Estante B1", 120.00,  "DISPONIBLE"},
    {"M-001",  "Servomotor SG90",              "Motores",             6,  5, "Estante B2", 180.00,  "DISPONIBLE"},
    {"M-002",  "Motor DC 6V",                  "Motores",             4,  5, "Estante B2", 95.00,   "DISPONIBLE"},
    {"MC-001", "Arduino UNO R3",               "Microcontroladores", 10,  3, "Armario C1", 850.00,  "DISPONIBLE"},
    {"MC-002", "ESP32 DevKit",                 "Microcontroladores",  2,  3, "Armario C1", 650.00,  "DISPONIBLE"},
    {"H-001",  "Multimetro digital",           "Herramientas",        5,  2, "Armario D1", 1200.00, "DISPONIBLE"},
    {"H-002",  "Soldador 40W",                 "Herramientas",        3,  2, "Armario D1", 450.00,  "EN REPARACION"},
};

#define NUM_MUESTRA ((int)(sizeof MUESTRA / sizeof MUESTRA[0]))

void cargar_datos_ejemplo(void)
{
    int total;
    Articulo *existentes = articulo_cargar_todos(&total);

    if (existentes != NULL) {
        free(existentes);
        printf("\nEl inventario ya tiene articulos. Los datos de ejemplo solo se cargan en un inventario vacio.\n");
        return;
    }

    for (const DatosEjemplo *d = MUESTRA; d < MUESTRA + NUM_MUESTRA; d++) {
        Articulo a;
        memset(&a, 0, sizeof a);
        snprintf(a.codigo, sizeof a.codigo, "%s", d->codigo);
        snprintf(a.nombre, sizeof a.nombre, "%s", d->nombre);
        snprintf(a.categoria, sizeof a.categoria, "%s", d->categoria);
        a.cantidad = d->cantidad;
        a.minimo = d->minimo;
        snprintf(a.ubicacion, sizeof a.ubicacion, "%s", d->ubicacion);
        a.precio = d->precio;
        snprintf(a.estado, sizeof a.estado, "%s", d->estado);

        int id = articulo_insertar(&a);
        if (id > 0) {
            movimiento_registrar_inicial(id, a.cantidad);
        }
    }

    /* Algunas salidas para que el historial tenga datos */
    Articulo a;
    if (articulo_buscar_codigo("R-001", &a) == 1) {
        movimiento_registrar(a.id, "SALIDA", 20, "Practica de laboratorio 1");
    }
    if (articulo_buscar_codigo("S-001", &a) == 1) {
        movimiento_registrar(a.id, "SALIDA", 2, "Proyecto de robotica");
    }

    printf("\nSe cargaron %d articulos de ejemplo.\n", NUM_MUESTRA);
}
