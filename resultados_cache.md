# Resultados de las pruebas de caché — Snake en Ripes

## Condiciones de la prueba

- Programa: `snake.c` con `MODO_PRUEBA 1` (piloto automático en zigzag, semilla fija, una sola partida; el programa termina solo).
- Simulador: Ripes, procesador de 5 etapas (RV32IMC).
- Matriz de LEDs de 20x20 (celdas lógicas de 2x2), D-Pad 0 y Switches 0.
- Caché medida: **L1 Data Cache**.
- Parámetros que se dejaron iguales en las 6 pruebas: 2^2 palabras por línea (4 palabras), política de reemplazo LRU, Write-back, Write allocate.
- Accesos totales a la caché de datos en cada corrida: **22,229** (idéntico en las 6, lo que confirma que el programa hace lo mismo en cada prueba).

## Resultados

| # | Configuración | 2^N Sets | Ways | Hits | Misses | Hit rate | Writebacks | Tamaño (bits) |
|---|---|---|---|---|---|---|---|---|
| 1 | Mapeo directo, 4 líneas | 2^2 = 4 | 1 | 16,336 | 5,893 | 73.49 % | 2,813 | 628 |
| 2 | Asociativa, 2 conjuntos × 2 vías | 2^1 = 2 | 2 | 17,969 | 4,260 | 80.84 % | 2,325 | 632 |
| 3 | Totalmente asociativa, 4 vías | 2^0 = 1 | 4 | 18,589 | 3,640 | 83.62 % | 2,124 | 640 |
| 4 | Mapeo directo, 16 líneas | 2^4 = 16 | 1 | 20,270 | 1,959 | 91.19 % | 1,184 | 2,480 |
| 5 | Asociativa, 4 conjuntos × 4 vías | 2^2 = 4 | 4 | 21,185 | 1,044 | 95.30 % | 593 | 2,528 |
| 6 | Totalmente asociativa, 16 vías | 2^0 = 1 | 16 | 21,883 | 346 | **98.44 %** | 323 | 2,592 |

Hit rate = hits / (hits + misses).

## Caché de instrucciones (referencia)

La caché de instrucciones (L1 Instr. Cache) se dejó con su configuración por defecto en todas las pruebas (mapeo directo, 2^5 = 32 líneas, 4 palabras por línea, 4,928 bits), por lo que su resultado es el mismo en las 6 corridas:

| Hits | Misses | Accesos | Hit rate |
|---|---|---|---|
| 66,856 | 4,472 | 71,328 | 93.73 % |

## ¿Cuál configuración tiene el mejor hit rate?

La **número 6 (totalmente asociativa con 16 vías)**, con 98.44 % de hit rate y solo 346 misses.

## Observaciones

- **Con el mismo número de líneas, más asociatividad da mejor hit rate.** Con 4 líneas: 73.49 % (directo) → 80.84 % (2 vías) → 83.62 % (4 vías). Con 16 líneas: 91.19 % → 95.30 % → 98.44 %.
- **La capacidad pesa más que la asociatividad.** Cualquier configuración de 16 líneas supera a todas las de 4 líneas; incluso el mapeo directo de 16 líneas (91.19 %) es mejor que la totalmente asociativa de 4 vías (83.62 %).
- **Los writebacks bajan al crecer la caché** (de 2,813 a 323), es decir, hay menos expulsiones de líneas modificadas hacia memoria.
- **Costo:** el tamaño en bits crece con la caché y con la asociatividad (628 → 2,592 bits). Pasar de la mejor opción de mapeo directo (opción 4) a la totalmente asociativa de 16 vías (opción 6) mejora el hit rate unos 7 puntos porcentuales con solo 112 bits más en este modelo, pero en hardware real más vías implican más comparadores y mayor latencia de acceso.
- Estos resultados aplican a este programa (piloto automático, semilla fija) y al modelo de Ripes, donde las escrituras a la matriz de LEDs pasan por la caché de datos.
