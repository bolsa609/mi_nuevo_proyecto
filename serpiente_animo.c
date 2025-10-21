#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h> // Para sleep

// --- Definiciones de Dimensiones y Constantes (Usando Strings) ---
// NOTA: Los caracteres multibyte (emojis) deben definirse como cadenas ("")
#define MAX_FILAS 40
#define MAX_COLS 100
#define RATON_STR "🐭"
#define SERPIENTE_STR "🐍"
#define ESTELA_STR "-" // El guion puede seguir siendo char si prefieres, pero lo dejamos string por consistencia
#define ESTRELLA_STR "⭐"
#define MSJ_ANIMO "¡CORRE A POR LAS 5 ESTRELLAS! ¡SAL DE TU DEPRE! ¡COMETE EL MUNDO! O YO TE COMO COMO ME COMERÉ A TU RATÓN PEQUEÑO."
#define LONGITUD_SERPIENTE 4 

// --- Funciones de la Aplicación ---

// Inicializa ncurses y configura la pantalla
void inicializar_ncurses() {
    initscr();              // Inicia el modo ncurses
    curs_set(0);            // Oculta el cursor
    noecho();               // No muestra los caracteres que escribe el usuario
    cbreak();               // Habilita la entrada sin necesidad de presionar Enter
    keypad(stdscr, TRUE);   // Permite la captura de teclas especiales
    timeout(50);            // Espera 50ms por una tecla
    
    // Inicia los colores (si el terminal lo soporta)
    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_YELLOW, COLOR_BLACK); // Estrellas
        init_pair(2, COLOR_RED, COLOR_BLACK);    // Título / Ánimo
        init_pair(3, COLOR_GREEN, COLOR_BLACK);  // Ratón / Fenómeno
    }
}

// Dibuja las 5 estrellas en forma de X
void dibujar_estrellas(int start_row, int start_col) {
    attron(COLOR_PAIR(1)); // Color amarillo para las estrellas
    // Usamos mvprintw para imprimir cadenas
    mvprintw(start_row,     start_col,     ESTRELLA_STR);
    mvprintw(start_row + 1, start_col - 1, ESTRELLA_STR);
    mvprintw(start_row + 1, start_col + 1, ESTRELLA_STR);
    mvprintw(start_row + 2, start_col,     ESTRELLA_STR);
    mvprintw(start_row + 3, start_col,     ESTRELLA_STR);
    attroff(COLOR_PAIR(1));
}

// Muestra la pantalla de inicio y pide la calificación
int pantalla_inicio(int max_filas, int max_cols) {
    int estrellas = 0;
    
    // Título y pregunta
    attron(COLOR_PAIR(2) | A_BOLD);
    mvprintw(max_filas / 2 - 10, max_cols / 2 - 20, "TIENES 5 ESTRELLAS HOY?");
    attroff(COLOR_PAIR(2) | A_BOLD);

    mvprintw(max_filas / 2 - 8, max_cols / 2 - 25, "¿CÓMO TE SIENTES HOY? ELIGE UNA OPCIÓN:");

    // Dibuja las 5 estrellas
    dibujar_estrellas(max_filas / 2 - 5, max_cols / 2);

    // Opciones de calificación
    attron(COLOR_PAIR(3) | A_STANDOUT); // Fondo resaltado
    mvprintw(max_filas / 2 + 5, max_cols / 2 - 10, " 1 ");
    mvprintw(max_filas / 2 + 5, max_cols / 2 - 5, " 2 ");
    mvprintw(max_filas / 2 + 5, max_cols / 2, " 3 ");
    mvprintw(max_filas / 2 + 5, max_cols / 2 + 5, " 4 ");
    mvprintw(max_filas / 2 + 5, max_cols / 2 + 10, " 5 ");
    attroff(COLOR_PAIR(3) | A_STANDOUT);

    refresh(); // Muestra el contenido

    // Espera a que el usuario presione 1, 2, 3, 4 o 5
    int ch;
    while (1) {
        ch = getch();
        if (ch >= '1' && ch <= '5') {
            estrellas = ch - '0'; // Convierte el carácter a entero
            break;
        }
    }
    return estrellas;
}

// Bucle de animación de la serpiente (Modo Ánimo)
void modo_animacion(int max_filas, int max_cols) {
    int serpiente_y = max_filas / 2;
    int serpiente_x = max_cols / 2;
    int raton_y, raton_x;
    int dx = 1, dy = 0; // Dirección inicial (derecha)
    int velocidad = 1; 
    
    // El ancho de un emoji es de 2 caracteres en el terminal, pero ncurses lo maneja
    // Lo importante es la longitud de la cadena de estela, no el tamaño del char
    const int LONG_ESTELA_MAX = 5; 

    // Inicializa la posición del ratón
    srand(time(NULL));
    raton_y = rand() % (max_filas - 4) + 2;
    raton_x = rand() % (max_cols - 4) + 2;

    // Posiciones anteriores para la estela (historial)
    int historial_x[LONGITUD_SERPIENTE];
    int historial_y[LONGITUD_SERPIENTE];
    char historial_msj[LONGITUD_SERPIENTE][LONG_ESTELA_MAX]; 
    int msj_idx = 0;
    
    for (int i = 0; i < LONGITUD_SERPIENTE; i++) {
        historial_x[i] = serpiente_x;
        historial_y[i] = serpiente_y;
        strcpy(historial_msj[i], " "); // Inicializar con espacio
    }

    // Título de la animación
    attron(COLOR_PAIR(2) | A_BLINK);
    mvprintw(1, 2, "¡YO TE COMO! TOCA 6 VECES LA PANTALLA PARA COGER LAS 6 ESTRELLAS.");
    attroff(COLOR_PAIR(2) | A_BLINK);

    // Contador de toques para salir
    int toques_restantes = 6;
    mvprintw(2, 2, "TOQUES RESTANTES: %d", toques_restantes);

    while (toques_restantes > 0) {
        // --- 1. Borrar la cola (el último segmento de la estela) ---
        // Borramos 2 espacios para asegurar que el emoji multibyte se borre
        mvprintw(historial_y[LONGITUD_SERPIENTE - 1], historial_x[LONGITUD_SERPIENTE - 1], "  ");

        // --- 2. Actualizar el Historial (Mover la cola hacia adelante) ---
        for (int i = LONGITUD_SERPIENTE - 1; i > 0; i--) {
            historial_x[i] = historial_x[i - 1];
            historial_y[i] = historial_y[i - 1];
            strcpy(historial_msj[i], historial_msj[i - 1]);
        }
        
        // --- 3. Calcular Nueva Posición y Estela ---
        // La cabeza toma la posición anterior del primer segmento
        historial_x[0] = serpiente_x;
        historial_y[0] = serpiente_y;
        
        // Añadir una letra del mensaje a la estela
        int msj_len = strlen(MSJ_ANIMO);
        // La estela de la serpiente ahora será un guión, seguido de la letra del mensaje
        snprintf(historial_msj[0], LONG_ESTELA_MAX, "%s", ESTELA_STR); 
        
        // --- 4. Movimiento de la Serpiente (Serpiente busca al ratón) ---
        // Movimiento simple hacia el ratón
        if (serpiente_y < raton_y) dy = 1;
        else if (serpiente_y > raton_y) dy = -1;
        else dy = 0;

        if (serpiente_x < raton_x) dx = 1;
        else if (serpiente_x > raton_x) dx = -1;
        else dx = 0;
        
        // Evitar que se quede quieta y asegurar movimiento diagonal o en zigzag
        if (dx == 0 && dy != 0) {
            dx = (rand() % 2) * 2 - 1; // Mueve aleatoriamente en X si solo necesita moverse en Y
        } else if (dy == 0 && dx != 0) {
            dy = (rand() % 2) * 2 - 1; // Mueve aleatoriamente en Y si solo necesita moverse en X
        }
        
        serpiente_y += dy * velocidad;
        serpiente_x += dx * velocidad;

        // Limitar a los bordes de la pantalla
        serpiente_y = serpiente_y > max_filas - 2 ? max_filas - 2 : serpiente_y;
        serpiente_y = serpiente_y < 2 ? 2 : serpiente_y;
        serpiente_x = serpiente_x > max_cols - 2 ? max_cols - 2 : serpiente_x;
        serpiente_x = serpiente_x < 2 ? 2 : serpiente_x;
        

        // --- 5. Dibujar ---
        clear(); // Limpiamos toda la pantalla en cada frame para simplificar el dibujo de la estela
        
        // Redibujar el título
        attron(COLOR_PAIR(2) | A_BLINK);
        mvprintw(1, 2, "¡YO TE COMO! TOCA 6 VECES LA PANTALLA PARA COGER LAS 6 ESTRELLAS.");
        attroff(COLOR_PAIR(2) | A_BLINK);
        mvprintw(2, 2, "TOQUES RESTANTES: %d  ", toques_restantes);
        
        // Dibujar el ratón (Objetivo)
        attron(COLOR_PAIR(3) | A_BOLD);
        mvprintw(raton_y, raton_x, RATON_STR);
        attroff(COLOR_PAIR(3) | A_BOLD);
        
        // Dibujar la estela de ánimo (guiones) y el mensaje de ánimo como una "cola"
        attron(COLOR_PAIR(1));
        for (int i = 1; i < LONGITUD_SERPIENTE; i++) {
            // Dibujamos la estela de guiones
            mvprintw(historial_y[i], historial_x[i], "%s", ESTELA_STR);
            // Escribimos el mensaje detrás de la estela
            mvprintw(historial_y[i], historial_x[i] + 1, "%c", MSJ_ANIMO[msj_idx % msj_len]);
        }
        attroff(COLOR_PAIR(1));
        msj_idx++; // Avanzamos la letra del mensaje
        
        // Dibujar la cabeza de la serpiente
        attron(COLOR_PAIR(2) | A_BOLD);
        mvprintw(serpiente_y, serpiente_x, SERPIENTE_STR);
        attroff(COLOR_PAIR(2) | A_BOLD);
        
        refresh(); // Muestra todos los cambios en la pantalla

        // --- 6. Interacción del Usuario (Toque/Tecla) ---
        int ch = getch();
        if (ch != ERR) {
            toques_restantes--;
            mvprintw(2, 2, "TOQUES RESTANTES: %d  ", toques_restantes);
            
            // Reubicar el ratón en cada toque
            raton_y = rand() % (max_filas - 4) + 2;
            raton_x = rand() % (max_cols - 4) + 2;
        }

        // Simular velocidad con usleep (microsegundos)
        usleep(80000); // 80 milisegundos de pausa
    }
}

// Muestra el mensaje de ánimo final
void mensaje_final(int max_filas, int max_cols, const char *mensaje) {
    clear();
    attron(COLOR_PAIR(3) | A_BOLD);
    // Nota: Usamos "%s" con mvprintw en lugar de solo 'mensaje' para evitar -Wformat-security
    mvprintw(max_filas / 2 - 2, max_cols / 2 - strlen(mensaje) / 2, "%s", mensaje);
    attroff(COLOR_PAIR(3) | A_BOLD);
    mvprintw(max_filas / 2 + 2, max_cols / 2 - 20, "¡PROGRAMA FINALIZADO! Presiona cualquier tecla para salir.");
    refresh();
    timeout(-1); // Espera indefinidamente
    getch();
}

int main() {
    inicializar_ncurses();
    
    int max_filas, max_cols;
    getmaxyx(stdscr, max_filas, max_cols); 
    
    // Asegurar un tamaño mínimo para la animación
    if (max_filas < 20 || max_cols < 60) {
        endwin();
        printf("Tu terminal es demasiado pequeña. Necesitas al menos 20 filas y 60 columnas.\n");
        return 1;
    }

    int calificacion = pantalla_inicio(max_filas, max_cols);

    if (calificacion <= 3) {
        modo_animacion(max_filas, max_cols);
        mensaje_final(max_filas, max_cols, "¡CONSEGUISTE LAS ESTRELLAS! ERES INVENCIBLE.");
    } else {
        mensaje_final(max_filas, max_cols, "¡FENÓMENO! ERES UNA ESTRELLA DESDE EL INICIO. ¡HASTA LUEGO!");
    }

    endwin(); // Finaliza el modo ncurses y restaura la terminal
    return 0;
}
