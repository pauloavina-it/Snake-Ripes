# Práctica 2 — Snake en C sobre Ripes

**Materia:** Organización y Arquitectura de Computadoras — ITESO

**Integrantes:**
- Pedro Jesús Rodríguez Quezada
- Paulo Ignacio Aviña González

## Descripción

Juego **Snake** escrito en C y ejecutado en el simulador **Ripes** (RISC-V, procesador de 5 etapas). El juego se muestra en una matriz de LEDs, se controla con un D-Pad y se reinicia con un switch.

- **Serpiente:** empieza como un bloque de 2×2 LEDs rojos y crece 2×2 por cada manzana.
- **Manzana:** bloque de 2×2 LEDs verdes, colocado en una celda libre de forma pseudoaleatoria.
- **Fin de la partida:** la serpiente choca con un borde o consigo misma.

Con una matriz de 20×20 LEDs y celdas de 2×2, el tablero lógico es de 10×10 celdas.

## Periféricos usados en Ripes

| Periférico | Uso |
|---|---|
| LED Matrix 0 (20×20) | Pantalla del juego |
| D-Pad 0 | Control de la dirección |
| Switches 0 | El switch 0 reinicia la partida |

Las direcciones de los periféricos no están escritas a mano: se toman de `ripes_system.h`, que Ripes genera según los periféricos configurados.

## Cómo ejecutarlo

1. Abre Ripes y elige el procesador **RV32IMC de 5 etapas**.
2. En la pestaña **I/O**, agrega **LED Matrix 0** (configurada a 20×20), **D-Pad 0** y **Switches 0**.
3. En la pestaña **Editor**, pega el contenido de `snake.c`. Debe tener `#define MODO_PRUEBA 0`.
4. Compila con el martillo y reinicia con ↻.
5. Ejecuta con ⏩ (velocidad máxima).
6. En **I/O**, haz clic en la ventana del D-Pad y juega con las flechas del teclado o con WASD.
7. Para jugar otra vez, cambia de posición el switch 0.

## Controles

| Acción | Control |
|---|---|
| Moverse | Flechas o WASD en el D-Pad |
| Reiniciar partida | Cambiar de posición el switch 0 |

La serpiente no puede dar reversa directa sobre sí misma.

## Modo prueba

El código incluye la bandera `MODO_PRUEBA`:

- `0`: modo juego normal, controlado por el D-Pad.
- `1`: un piloto automático recorre el tablero en zigzag. La partida es determinista y el programa termina al acabarla, de modo que los contadores de la caché quedan fijos. Se usó para comparar las configuraciones de caché con una carga idéntica.

## Pruebas de caché

Se midió el **hit rate de la caché de datos** con seis configuraciones, con el programa corriendo en modo prueba:

1. Mapeo directo, 4 líneas
2. 2 conjuntos × 2 vías
3. Totalmente asociativa, 4 vías
4. Mapeo directo, 16 líneas
5. 4 conjuntos × 4 vías
6. Totalmente asociativa, 16 vías

Los resultados, la comparación y la configuración con mejor desempeño están en [`resultados_cache.md`](resultados_cache.md). Las capturas de cada prueba están en la carpeta [`capturas/`](capturas/).

## Diagrama de flujo

![Diagrama de flujo del juego](snake_flujo.png)

## Estructura del repositorio

```
.
├── snake.c               # Código fuente del juego
├── resultados_cache.md   # Resultados de las 6 configuraciones de caché
├── capturas/             # Capturas de Ripes (juego y pruebas de caché)
├── snake_flujo.png       # Diagrama de flujo
└── README.md
```
