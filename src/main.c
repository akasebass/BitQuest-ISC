/* 
  main.c  en fase 2 se hara el flujo completo de los 3 niveles
 */
#include <stdio.h>
#include <conio.h>
#include "juego.h"

int main(void)
{
    Jugador j;
    int nivel, resultado;
    int monedas_totales  = 0;   /* acumulado entre niveles */
    int pasos_totales    = 0;

    /* -------- pantalla de bienvenida -------- */
    limpiar_pantalla();
    printf("\n");
    printf("  =============================================\n");
    printf("    BitQuest: Explorador de Matrices\n");
    printf("         C + NASM de 64 bits\n");
    printf("  =============================================\n\n");
    printf("  Controles:\n");
    printf("    W / A / S / D  ->  Moverse\n");
    printf("    Q              ->  Salir\n\n");
    printf("  Objetivo:\n");
    printf("    Recoge la llave [K], abre la puerta [D]\n");
    printf("    y llega a la salida [E] en cada nivel.\n\n");
    printf("  Presiona cualquier tecla para comenzar...\n");
    _getch();

    /* inicializar puntaje antes del primer nivel */
    j.puntaje = 0;

    /* --- bucle de niveles ---- */
    for (nivel = 1; nivel <= 3; nivel++) {
        limpiar_pantalla();
        printf("\n");
        printf("  =============================================\n");
        printf("           NIVEL %d                           \n", nivel);
        printf("  =============================================\n");
        printf("  Presiona cualquier tecla para empezar...\n");
        _getch();

        iniciar_nivel(nivel, &j);
        resultado = game_loop(nivel, &j);

        if (resultado == 0) {
            /* jugador presiono Q */
            limpiar_pantalla();
            printf("\n  Juego terminado. Hasta la proxima!\n\n");
            return 0;
        }

        /* para acumular estadisticas entre los niveles */
        monedas_totales += j.monedas;
        pasos_totales   += j.pasos;
    }

    /* ----- resumen final ------------ */
    limpiar_pantalla();
    printf("\n");
    printf("  =================================\n");
    printf("    JUEGO COMPLETADO!\n");
    printf("  =================================\n");
    printf("  Monedas totales  : %d\n", monedas_totales);
    printf("  Pasos totales    : %d\n", pasos_totales);
    printf("  Niveles completados : 3\n");
    printf("  Puntaje final    : %lld\n", j.puntaje);
    printf("  =================================\n\n");
    printf("  Presiona cualquier tecla para salir...\n");
    _getch();

    return 0;
}