# MecaStock

Sistema de gestión y control de inventario para talleres y laboratorios de
Mecatrónica, desarrollado en **C** con **SQLite** y una interfaz de consola.

Proyecto final de **Programación para Mecatrónica (TI-101)**.
Autor: Junior N. Reyes.

## Funcionalidades

| Módulo | Qué permite |
|---|---|
| Gestión de artículos | Registrar, listar, consultar, modificar y eliminar artículos |
| Entradas y salidas | Registrar material recibido y utilizado; las existencias se actualizan solas y nunca quedan en negativo |
| Búsqueda | Por código (búsqueda binaria), por nombre o categoría (búsqueda lineal parcial) |
| Clasificación | Ordenar por nombre, categoría o cantidad, ascendente o descendente |
| Alertas | Artículos con existencias por debajo de su nivel mínimo |
| Historial | Entradas y salidas, general o por artículo |
| Reportes | Resumen general, totales por categoría e inventario valorizado |

Cada artículo guarda: código, nombre, categoría, cantidad, nivel mínimo,
ubicación, precio unitario y estado.

## Requisitos

- Compilador de C (`gcc`)
- `make`
- Biblioteca de desarrollo de SQLite

### Linux (Ubuntu/Debian)

```bash
sudo apt install build-essential libsqlite3-dev
make
./mecastock
```

### macOS

```bash
brew install sqlite
make
./mecastock
```

### Windows (MinGW / MSYS2)

La forma más simple es usar el *amalgamation* de SQLite:

1. Descargar `sqlite-amalgamation` desde <https://www.sqlite.org/download.html>.
2. Copiar `sqlite3.c` y `sqlite3.h` a una carpeta `lib/` dentro del proyecto.
3. Compilar:

```bash
gcc -Wall -Wextra -std=c11 -Iinclude -Ilib src/*.c lib/sqlite3.c -o mecastock
./mecastock
```

> Los textos del programa no llevan tildes para evitar problemas de
> codificación en la consola de Windows.

## Uso rápido

Al abrir el programa, la opción **8** carga componentes de ejemplo para
probarlo de inmediato. La base de datos se guarda en `mecastock.db`, en la
carpeta desde la que se ejecuta el programa (se crea sola la primera vez).

## Estructura

```
mecastock/
├── include/        Archivos de cabecera (.h)
├── src/
│   ├── main.c            Menú principal
│   ├── db.c              Conexión a SQLite y creación de tablas
│   ├── articulos.c       Estructura Articulo y gestión de artículos
│   ├── movimientos.c     Entradas, salidas e historial
│   ├── busqueda.c        Búsqueda binaria y lineal
│   ├── clasificacion.c   Ordenamiento por inserción
│   ├── alertas.c         Existencias bajas
│   ├── reportes.c        Reportes del inventario
│   ├── ejemplo.c         Datos de muestra
│   └── utilidades.c      Lectura y validación de datos, manejo de cadenas
├── Makefile
└── README.md
```

## Base de datos

- **articulos**: `id`, `codigo` (único), `nombre`, `categoria`, `cantidad`,
  `minimo`, `ubicacion`, `precio`, `estado`.
- **movimientos**: `id`, `articulo_id`, `tipo` (ENTRADA/SALIDA), `cantidad`,
  `fecha`, `motivo`.

Las entradas y salidas se guardan en una **transacción**: o se actualizan las
existencias y el historial juntos, o no se guarda nada.

## Conocimientos aplicados

- Variables, constantes, tipos de datos, operadores y estructuras de control
- Funciones y programación modular (varios `.c` y `.h`)
- Variables globales estáticas (`conexion` en `db.c`)
- Arreglos y cadenas de caracteres (`string.h`, `ctype.h`)
- Estructuras (`struct Articulo`)
- Punteros, aritmética de punteros y memoria dinámica (`malloc` / `free`)
- Algoritmos de búsqueda (binaria y lineal) y de clasificación (inserción)
- Biblioteca estándar de C y entrada/salida de datos
- Almacenamiento con SQLite

## Alcance

Primera versión: un solo usuario y consola. No incluye interfaz gráfica ni
administración de múltiples usuarios.
