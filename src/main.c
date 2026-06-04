/* =========================================================
   main.c   fase 5
   ya tiene el flujo completo de los 3 niveles
   con pantalla de bienvenida y resumen final
   ========================================================= */
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include "juego.h"

/* para imprimir el banner bonito al inicio */
static void pantalla_bienvenida(void)
{
    limpiar_pantalla();
    printf("\n");

    set_color(COLOR_AZUL_V);
    printf("  +-------------------------------------------+\n");
    printf("  |                                           |\n");
    printf("  |");
    set_color(COLOR_CIAN_V);
    printf("    BitQuest: Explorador de Matrices       ");
    set_color(COLOR_AZUL_V);
    printf("|\n");
    printf("  |");
    set_color(COLOR_AMARILLO_V);
    printf("         C  +  NASM  64 bits               ");
    set_color(COLOR_AZUL_V);
    printf("|\n");
    printf("  |                                           |\n");
    printf("  +-------------------------------------------+\n");
    printf("  |                                           |\n");
    printf("  |");
    reset_color();
    printf("  CONTROLES:                               ");
    set_color(COLOR_AZUL_V);
    printf("|\n");
    printf("  |");
    set_color(COLOR_VERDE_V);
    printf("    W / A / S / D  ->  Moverse             ");
    set_color(COLOR_AZUL_V);
    printf("|\n");
    printf("  |");
    set_color(COLOR_ROJO_V);
    printf("    Q              ->  Salir               ");
    set_color(COLOR_AZUL_V);
    printf("|\n");
    printf("  |                                           |\n");
    printf("  |");
    reset_color();
    printf("  OBJETIVO:                                ");
    set_color(COLOR_AZUL_V);
    printf("|\n");
    printf("  |");
    set_color(COLOR_AMARILLO_V);
    printf("    Recoge [M] monedas                     ");
    set_color(COLOR_AZUL_V);
    printf("|\n");
    printf("  |");
    set_color(COLOR_AMARILLO_V);
    printf("    Agarra [K] la llave                    ");
    set_color(COLOR_AZUL_V);
    printf("|\n");
    printf("  |");
    set_color(COLOR_ROJO_V);
    printf("    Abre   [D] la puerta                   ");
    set_color(COLOR_AZUL_V);
    printf("|\n");
    printf("  |");
    set_color(COLOR_CIAN_V);
    printf("    Llega  [E] a la salida                 ");
    set_color(COLOR_AZUL_V);
    printf("|\n");
    printf("  |                                           |\n");
    printf("  +-------------------------------------------+\n\n\n");
    reset_color();
    printf("\n  Presione cualquier tecla para empezar...\n");
    _getch();
}

static void pantalla_victoria(int mon_total, long long mon_posibles,
                              int pasos_total, long long puntaje_final)
{
    limpiar_pantalla();
    printf("\n");
    set_color(COLOR_AMARILLO_V);
    printf("  +-------------------------------------------+\n");
    printf("  |                                           |\n");
    printf("  |");
    set_color(COLOR_CIAN_V);
    printf("        JUEGO COMPLETADO!!!                ");
    set_color(COLOR_AMARILLO_V);
    printf("|\n");
    printf("  |                                           |\n");
    printf("  +-------------------------------------------+\n");
    printf("  |                                           |\n");
    reset_color();
    printf("  |  Monedas totales : ");
    set_color(COLOR_AMARILLO_V);
    printf("%3d / %-3lld", mon_total, mon_posibles);
    reset_color();
    printf("              |\n");
    printf("  |  Pasos totales   : ");
    set_color(COLOR_BLANCO);
    printf("%-6d", pasos_total);
    reset_color();
    printf("                 |\n");
    printf("  |  Niveles         : ");
    set_color(COLOR_VERDE_V);
    printf("3 / 3");
    reset_color();
    printf("                   |\n");
    printf("  |  Puntaje Final   : ");
    set_color(COLOR_CIAN_V);
    printf("%-8lld", puntaje_final);
    reset_color();
    printf("                |\n");
    set_color(COLOR_AMARILLO_V);
    printf("  |                                           |\n");
    printf("  +-------------------------------------------+\n");
    reset_color();
    printf("\n  Gracias por jugar BitQuest!\n\n\n");
    printf("  Presione cualquier tecla para salir...\n");
    _getch();
}

int main(void)
{
    Jugador j;
    int nivel;
    int resultado;

    /* acumuladores para el resumen final */
    int mon_total = 0;          /* monedas recogidas en total    */
    long long mon_posibles = 0; /* monedas disponibles en total  */
    int pasos_total = 0;        /* pasos dados en todos los niv  */

    /* inicializar puntaje acumulado antes de entrar a los niveles */
    j.puntaje = 0;

    /* pantalla de bienvenida */
    pantalla_bienvenida();

    /* ============================================================
       bucle de los 3 niveles
       ============================================================ */
    for (nivel = 1; nivel <= 3; nivel++)
    {

        /* aviso de que empieza un nivel nuevo */
        limpiar_pantalla();
        printf("\n");
        printf("  =============================================\n");
        printf("              NIVEL %d                         \n", nivel);

        switch (nivel)
        {
        case 1:
            printf("     Laberinto Basico\n");
            break;
        case 2:
            printf("     Laberinto Intermedio\n");
            break;
        case 3:
            printf("     Laberinto Avanzado\n");
            break;
        }

        printf("  =============================================\n");
        printf("\n  Presione cualquier tecla para empezar...\n");
        _getch();

        /* construir mapa y resetear stats del jugador */
        iniciar_nivel(nivel, &j);

        /* correr el nivel */
        resultado = game_loop(nivel, &j);

        if (resultado == 0)
        {
            /* el jugador le dio para salir */
            limpiar_pantalla();
            printf("\n  Saliste del juego en el nivel %d\n", nivel);
            printf("  Monedas recogidas hasta ahora: %d\n",
                   mon_total + j.monedas);
            printf("  Puntaje parcial                 : %lld\n",
                   j.puntaje);
            printf("\n  Hasta la proxima!\n\n");
            return 0;
        }

        /* acumular stats del nivel que acabo de pasar */
        mon_total += j.monedas;
        pasos_total += j.pasos;

        /* contar con nasm cuantas monedas tenia disponibles ese nivel */
        char (*mapa_actual)[COLS_MAPA];
        switch (nivel)
        {
        case 1:
            mapa_actual = mapa1;
            break;
        case 2:
            mapa_actual = mapa2;
            break;
        default:
            mapa_actual = mapa3;
            break;
        }
        /* las que aun quedaron en el mapa + las que agarro */
        long long quedaron = contar_caracteres(
            (const char *)mapa_actual,
            (long long)(FILAS_MAPA * COLS_MAPA),
            CHAR_MONEDA);
        mon_posibles += quedaron + j.monedas;
    }

    /* ============================================================
       pantalla de victoria final
       ============================================================ */
    pantalla_victoria(mon_total, mon_posibles,
                      pasos_total, j.puntaje);

    return 0;
}