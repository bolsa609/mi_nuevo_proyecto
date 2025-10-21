#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h> // Para la función usleep

// --- CONSTANTES DEL JUEGO (AJUSTADAS PARA TU TELÉFONO) ---
#define MIN_FILAS_JUEGO 18  // Requisito de Filas ajustado
#define MIN_COLS_JUEGO 40   // Requisito de Columnas ajustado
#define MAX_LONGITUD 1000   // Longitud máxima de la cola
#define RETRASO_BASE 150000 // Retraso inicial para la velocidad de la serpiente (en microsegundos)

// Caracteres con codificación ASCII simple (para evitar errores con emojis)
#define CUERPO_CHAR '#'
#define CABEZA_CHAR '@'
#define COMIDA_CHAR '*'

// Estructura para las coordenadas (x, y)
typedef struct {
    int x, y;
} Coordenada;

// Variables globales del juego
Coordenada serpiente[MAX_LONGITUD];
int serpiente_longitud;
int serpiente_x, serpiente_y; // Cabeza de la serpiente
int direccion; // 0: derecha, 1: abajo, 2: izquierda, 3: arriba
int raton_x, raton_y;
int max_filas, max_cols;
long retraso;
int puntuacion;
bool juego_terminado;

// --- PROTOTIPOS DE FUNCIONES ---
void inicializar_juego();
void generar_raton();
void dibujar_marco();
void dibujar_juego();
void mover_serpiente();
bool verificar_colision();
void pantalla_final(const char *mensaje);

// --- MAIN ---
int main() {
    inicializar_juego();

    // Comprobación de tamaño de terminal ajustada
    if (LINES < MIN_FILAS_JUEGO || COLS < MIN_COLS_JUEGO) {
        endwin();
        printf("\nTu terminal es demasiado pequeña.\nNecesitas al menos %d filas y %d columnas.\n", MIN_FILAS_JUEGO, MIN_COLS_JUEGO);
        return 1;
    }

    // Inicializar dimensiones reales y juego
    max_filas = LINES;
    max_cols = COLS;
    retraso = RETRASO_BASE;
    generar_raton();
    
    // Bucle principal del juego
    while (!juego_terminado) {
        int tecla = getch();

        // Manejo de entrada
        if (tecla != ERR) {
            switch (tecla) {
                case KEY_RIGHT:
                    if (direccion != 2) direccion = 0;
                    break;
                case KEY_DOWN:
                    if (direccion != 3) direccion = 1;
                    break;
                case KEY_LEFT:
                    if (direccion != 0) direccion = 2;
                    break;
                case KEY_UP:
                    if (direccion != 1) direccion = 3;
                    break;
                case 'q':
                    juego_terminado = true;
                    break;
            }
        }
        
        mover_serpiente();
        
        // Verificar colisión consigo misma o con los bordes
        if (verificar_colision()) {
            juego_terminado = true;
            pantalla_final("¡Chocaste! Te pillé, intenta estar mejor.");
            break;
        }

        // Verificar si come el ratón
        if (serpiente_x == raton_x && serpiente_y == raton_y) {
            puntuacion++;
            serpiente_longitud++; // Hace la cola más larga
            generar_raton();
            // Aumentar la velocidad (opcional)
            if (retraso > 50000) retraso -= 5000;
        }

        // --- CONDICIÓN DE VICTORIA POR LLENAR PANTALLA ---
        // Si la longitud es casi el 95% del tablero disponible (para evitar bugs de llenado perfecto)
        if (serpiente_longitud >= (MIN_FILAS_JUEGO * MIN_COLS_JUEGO) * 0.95) {
            juego_terminado = true;
            pantalla_final("¡VICTORIA! ¡Ocupaste casi toda la pantalla!");
            break;
        }

        dibujar_juego();
        usleep(retraso);
    }

    endwin();
    return 0;
}

// --- IMPLEMENTACIÓN DE FUNCIONES ---
void inicializar_juego() {
    initscr();              // Iniciar modo ncurses
    curs_set(0);            // Ocultar el cursor
    noecho();               // No mostrar teclas de entrada
    keypad(stdscr, TRUE);   // Habilitar teclas de función (flechas)
    timeout(0);             // No bloquear al esperar entrada
    srand(time(NULL));      // Inicializar el generador de números aleatorios

    // Configuración inicial de la serpiente
    serpiente_longitud = 3;
    serpiente_x = 5;
    serpiente_y = 5;
    direccion = 0; // Inicia a la derecha
    puntuacion = 0;
    juego_terminado = false;
    
    for (int i = 0; i < serpiente_longitud; i++) {
        serpiente[i].x = serpiente_x - i;
        serpiente[i].y = serpiente_y;
    }
}

void generar_raton() {
    bool posicion_valida;
    do {
        posicion_valida = true;
        // El ratón aparece dentro del área de juego definida (40x18)
        raton_x = rand() % (MIN_COLS_JUEGO - 2) + 1; 
        raton_y = rand() % (MIN_FILAS_JUEGO - 2) + 1; 

        // Asegurarse de que no aparezca sobre la serpiente
        for (int i = 0; i < serpiente_longitud; i++) {
            if (serpiente[i].x == raton_x && serpiente[i].y == raton_y) {
                posicion_valida = false;
                break;
            }
        }
    } while (!posicion_valida);
}

void dibujar_marco() {
    // Dibuja el marco basándose en la resolución ajustada (40x18)
    for (int y = 0; y < MIN_FILAS_JUEGO; y++) {
        for (int x = 0; x < MIN_COLS_JUEGO; x++) {
            if (y == 0 || y == MIN_FILAS_JUEGO - 1 || x == 0 || x == MIN_COLS_JUEGO - 1) {
                mvprintw(y, x, "#");
            } else {
                mvprintw(y, x, " ");
            }
        }
    }
}

void dibujar_juego() {
    clear(); // Limpia la pantalla en cada frame
    dibujar_marco();

    // Dibuja el Ratón/Comida
    mvprintw(raton_y, raton_x, "%c", COMIDA_CHAR);

    // Dibuja la Serpiente (Cabeza y cuerpo)
    for (int i = 0; i < serpiente_longitud; i++) {
        if (i == 0) {
            mvprintw(serpiente[i].y, serpiente[i].x, "%c", CABEZA_CHAR); // Cabeza
        } else {
            mvprintw(serpiente[i].y, serpiente[i].x, "%c", CUERPO_CHAR); // Cuerpo
        }
    }

    // Dibuja la puntuación y las instrucciones
    mvprintw(MIN_FILAS_JUEGO, 1, "Puntuación: %d | Longitud: %d | Usa flechas/q para salir.", puntuacion, serpiente_longitud);
    refresh(); // Actualiza la pantalla
}

void mover_serpiente() {
    // Mueve la cola (todo el cuerpo)
    for (int i = serpiente_longitud - 1; i > 0; i--) {
        serpiente[i] = serpiente[i - 1];
    }

    // Mueve la cabeza
    switch (direccion) {
        case 0: serpiente_x++; break; // Derecha
        case 1: serpiente_y++; break; // Abajo
        case 2: serpiente_x--; break; // Izquierda
        case 3: serpiente_y--; break; // Arriba
    }
    serpiente[0].x = serpiente_x;
    serpiente[0].y = serpiente_y;
}

bool verificar_colision() {
    // Colisión con los bordes (marco de 40x18)
    if (serpiente_x <= 0 || serpiente_x >= MIN_COLS_JUEGO - 1 || 
        serpiente_y <= 0 || serpiente_y >= MIN_FILAS_JUEGO - 1) {
        return true;
    }

    // Colisión consigo misma (cuerpo)
    for (int i = 1; i < serpiente_longitud; i++) {
        if (serpiente_x == serpiente[i].x && serpiente_y == serpiente[i].y) {
            return true;
        }
    }
    return false;
}

// Pantalla final con el mensaje en grande (usando printf para la terminal normal)
void pantalla_final(const char *mensaje) {
    endwin(); // Sale del modo ncurses
    printf("\n\n");
    printf("=================================================================\n");
    printf(" %s\n", mensaje);
    printf("=================================================================\n");
    printf("\n\nPresiona ENTER para salir.\n");
    getchar(); // Espera una tecla
}

