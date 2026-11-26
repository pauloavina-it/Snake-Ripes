#include "ripes_system.h"

// ---------- Configuración ----------
#define CELL        2                                  // cada celda lógica = 2x2 LEDs
#define GRID_W      (LED_MATRIX_0_WIDTH  / CELL)
#define GRID_H      (LED_MATRIX_0_HEIGHT / CELL)
#define MAX_LEN     (GRID_W * GRID_H)

#define COLOR_OFF   0x000000
#define COLOR_SNAKE 0xff0000                           // rojo
#define COLOR_APPLE 0x00ff00                           // verde

// 0 = juego normal (con D-Pad). 1 = prueba de caché: piloto automático, sin esperas,
//     una sola partida y el programa termina solo (contadores de caché repetibles).
#ifndef MODO_PRUEBA
#define MODO_PRUEBA 0
#endif

#if MODO_PRUEBA
#define DELAY_ITER  1
#else
#define DELAY_ITER  2000                               // velocidad: más grande = más lento
#endif

enum { UP, DOWN, LEFT, RIGHT };

// ---------- Periféricos (siempre con los nombres de ripes_system.h) ----------
volatile unsigned int *led   = (volatile unsigned int *)LED_MATRIX_0_BASE;
volatile unsigned int *d_up  = (volatile unsigned int *)D_PAD_0_UP;
volatile unsigned int *d_dn  = (volatile unsigned int *)D_PAD_0_DOWN;
volatile unsigned int *d_lf  = (volatile unsigned int *)D_PAD_0_LEFT;
volatile unsigned int *d_rt  = (volatile unsigned int *)D_PAD_0_RIGHT;
volatile unsigned int *sw    = (volatile unsigned int *)SWITCHES_0_BASE;

// ---------- Estado del juego ----------
int snake_x[MAX_LEN];
int snake_y[MAX_LEN];       // índice 0 = cabeza
int len;
int dir, next_dir;
int apple_x, apple_y;
unsigned int seed = 12345;  // semilla fija -> corridas repetibles (útil para medir caché)

// ---------- Utilidades ----------
unsigned int next_rand(void) {
    seed = seed * 1103515245u + 12345u;
    return (seed >> 16) & 0x7fff;
}

// Índice del LED en la matriz: fila * ancho + columna
void draw_cell(int cx, int cy, unsigned int color) {
    for (int dy = 0; dy < CELL; dy++)
        for (int dx = 0; dx < CELL; dx++)
            led[(cy * CELL + dy) * LED_MATRIX_0_WIDTH + (cx * CELL + dx)] = color;
}

void clear_screen(void) {
    for (int i = 0; i < LED_MATRIX_0_WIDTH * LED_MATRIX_0_HEIGHT; i++)
        led[i] = COLOR_OFF;
}

int in_snake(int x, int y) {
    for (int i = 0; i < len; i++)
        if (snake_x[i] == x && snake_y[i] == y) return 1;
    return 0;
}

void place_apple(void) {
    do {
        apple_x = next_rand() % GRID_W;
        apple_y = next_rand() % GRID_H;
    } while (in_snake(apple_x, apple_y));
    draw_cell(apple_x, apple_y, COLOR_APPLE);
}

// Lee el D-Pad; no permite dar reversa directa
void read_input(void) {
    if (*d_up && dir != DOWN)  next_dir = UP;
    if (*d_dn && dir != UP)    next_dir = DOWN;
    if (*d_lf && dir != RIGHT) next_dir = LEFT;
    if (*d_rt && dir != LEFT)  next_dir = RIGHT;
}

// Espera entre pasos, leyendo el D-Pad todo el tiempo para no perder pulsaciones
void wait_and_read(void) {
    for (int i = 0; i < DELAY_ITER; i++)
        read_input();
}

#if MODO_PRUEBA
// Recorre el tablero en zigzag: filas pares hacia la derecha, impares hacia la izquierda
int autopilot(void) {
    int x = snake_x[0], y = snake_y[0];
    if (y % 2 == 0) return (x == GRID_W - 1) ? DOWN : RIGHT;
    else            return (x == 0)          ? DOWN : LEFT;
}
#endif

// Juega una partida; regresa cuando hay choque
void game(void) {
    clear_screen();
    len = 1;
#if MODO_PRUEBA
    snake_x[0] = 0;
    snake_y[0] = 0;
#else
    snake_x[0] = GRID_W / 2;
    snake_y[0] = GRID_H / 2;
#endif
    dir = RIGHT;
    next_dir = RIGHT;
    draw_cell(snake_x[0], snake_y[0], COLOR_SNAKE);
    place_apple();

    while (1) {
        wait_and_read();
#if MODO_PRUEBA
        next_dir = autopilot();
#endif
        dir = next_dir;

        int nx = snake_x[0];
        int ny = snake_y[0];
        if (dir == UP)    ny--;
        if (dir == DOWN)  ny++;
        if (dir == LEFT)  nx--;
        if (dir == RIGHT) nx++;

        // Choque con borde
        if (nx < 0 || nx >= GRID_W || ny < 0 || ny >= GRID_H) return;

        // Choque consigo misma (la cola se mueve, salvo que coma)
        int eat = (nx == apple_x && ny == apple_y);
        int limit = eat ? len : len - 1;
        for (int i = 0; i < limit; i++)
            if (snake_x[i] == nx && snake_y[i] == ny) return;

        if (eat) len++;
        else     draw_cell(snake_x[len - 1], snake_y[len - 1], COLOR_OFF);   // borra la cola

        for (int i = len - 1; i > 0; i--) {                                  // recorre el cuerpo
            snake_x[i] = snake_x[i - 1];
            snake_y[i] = snake_y[i - 1];
        }
        snake_x[0] = nx;
        snake_y[0] = ny;
        draw_cell(nx, ny, COLOR_SNAKE);

        if (eat) {
            if (len >= MAX_LEN) return;   // llenó todo el tablero
            place_apple();
        }
    }
}

int main(void) {
#if MODO_PRUEBA
    game();            // una sola partida; al terminar el programa se detiene
    return 0;
#else
    while (1) {
        game();
        // Fin del juego: reiniciar cambiando de posición el switch 0
        unsigned int prev = *sw & 1;
        while ((*sw & 1) == prev) { }
    }
    return 0;
#endif
}
