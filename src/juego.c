/*  juego.c Para la logica principal del juego */

#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include "juego.h"
#include "mapas.h"

/* 
 *  Mapas — mapas minimos de prueba (se ampliaran en proximas actualizaciones
 *  60x60 completos)
 **/
char mapa1[FILAS_MAPA][COLS_MAPA];
char mapa2[FILAS_MAPA][COLS_MAPA];
char mapa3[FILAS_MAPA][COLS_MAPA];

int inicio_fila[3] = {1, 1, 1};
int inicio_col[3]  = {1, 1, 1};

/* Rellena un mapa con un patron basico de prueba */
static void llenar_mapa_prueba(char mapa[FILAS_MAPA][COLS_MAPA])
{
    int f, c;
    for (f = 0; f < FILAS_MAPA; f++) {
        for (c = 0; c < COLS_MAPA; c++) {
            /* Borde exterior de paredes */
            if (f == 0 || f == FILAS_MAPA-1 || c == 0 || c == COLS_MAPA-1)
                mapa[f][c] = CHAR_PARED;
            else
                mapa[f][c] = CHAR_LIBRE;
        }
    }
    /* Salida de prueba */
    mapa[1][COLS_MAPA-2] = CHAR_SALIDA;
}

/* inicializar_jugador */
void inicializar_jugador(Jugador *j, int fila_inicio, int col_inicio, int nivel)
{
    j->fila        = fila_inicio;
    j->col         = col_inicio;
    j->monedas     = 0;
    j->pasos       = 0;
    j->tiene_llave = 0;
    j->nivel       = nivel;
    /* puntaje acumulado NO se reinicia entre niveles */
}

/*__________________________________
 *  limpiar_pantalla  (cross-platform mínimo)
 * _______________________________________________- */
void limpiar_pantalla(void)
{
    system("cls");          /* Windows */
}

/* ____________________________________________________________________
 *  iniciar_nivel  (stub — se implementa completamente en lo que es la fase 2)
 *__________________________________________________________________*/
void iniciar_nivel(int nivel, Jugador *j)
{
    char (*mapa)[COLS_MAPA];

    switch (nivel) {
        case 1: mapa = mapa1; llenar_mapa_prueba(mapa1); break;
        case 2: mapa = mapa2; llenar_mapa_prueba(mapa2); break;
        default: mapa = mapa3; llenar_mapa_prueba(mapa3); break;
    }

    inicializar_jugador(j, inicio_fila[nivel-1], inicio_col[nivel-1], nivel);
    (void)mapa; /*para evitar warning por ahora */
}

/* ______________________________________________________________
 *  game_loop  (stub — se implementa en Fase 2)
 * ____________________________________________________________- */
void game_loop(int nivel, Jugador *j)
{
    (void)nivel;
    (void)j;
    printf("  [game_loop] Pendiente de implementar en Fase 2.\n");
}