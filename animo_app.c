 #include <stdio.h>
    #include <stdlib.h> // Necesario para la función system()

    void limpiar_consola() {
        // Comando para limpiar la pantalla en Termux
        system("clear"); 
    }

    void mostrar_mensaje(int estrellas) {
        limpiar_consola();
        printf("==================================================\n");
        printf("         MOTOR DE ÁNIMO MÓVIL (Termux)\n");
        printf("==================================================\n\n");

        if (estrellas >= 1 && estrellas <= 3) {
            printf("⭐ Puntuación: %d estrellas ⭐\n\n", estrellas);
            printf("¡EH, TÚ! Aquí estás fuerte. Lo superarás y saldrás adelante.\n");
            printf("¡No te rindas, que la vida es un videojuego difícil pero épico! 😎\n");
        } else if (estrellas == 4 || estrellas == 5) {
            printf("⭐⭐⭐⭐⭐ Puntuación: %d estrellas ⭐⭐⭐⭐⭐\n\n", estrellas);
            printf("¡FENÓMENO! Ver esas %d estrellas me alegra el día.\n", estrellas);
            printf("¡Sigue así, campeón/a! 🥳\n");
        } else {
            // Este caso no debería pasar, pero es una protección
            printf("Error: Puntuación inválida.\n");
        }
    }

    int main() {
        int estrellas = 0;
        char entrada[10];

        // 1. Mensaje inicial
        limpiar_consola();
        printf("==================================================\n");
        printf("         MOTOR DE ÁNIMO MÓVIL (Termux)\n");
        printf("==================================================\n\n");
        printf("¡Buenos días! ¿Qué tal estás hoy?\n\n");
        printf("Califícate del 1 al 5 (1 es bajo, 5 es genial): ");

        // 2. Esperar la entrada del usuario
        if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
            printf("\nError al leer la entrada.\n");
            return 1;
        }

        // Convertir la entrada a número
        estrellas = atoi(entrada);

        // 3. Mostrar mensaje de ánimo si la entrada es válida
        if (estrellas >= 1 && estrellas <= 5) {
            mostrar_mensaje(estrellas);
        } else {
            printf("\nPor favor, introduce un número del 1 al 5.\n");
            return 1;
        }

        // 4. Esperar el mensaje final y "salir"
        printf("\n\n--------------------------------------------------\n");
        printf("Presiona ENTER para finalizar y 'salir'.\n");
        
        // Limpiar buffer de entrada y esperar Enter
        while ((getchar()) != '\n'); 
        
        limpiar_consola();
        printf("¡Has terminado la sesión! Esperamos que te sientas mejor. ¡Hasta luego!\n");
        
        return 0; // El programa finaliza
    }
