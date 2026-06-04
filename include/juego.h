#ifndef JUEGO_H
#define JUEGO_H

/*  juego.h — viewport 20x20 y game loop*/

#include <stdio.h>

/* dimensiones del mapa y viewport */
#define FILAS_MAPA      60
#define COLS_MAPA       60
#define VIEWPORT_FILAS  20
#define VIEWPORT_COLS   20

/* caracteres del juego */
#define CHAR_PARED      '#'
#define CHAR_LIBRE      '.'
#define CHAR_JUGADOR    'P'
#define CHAR_MONEDA     'M'
#define CHAR_LLAVE      'K'
#define CHAR_PUERTA     'D'
#define CHAR_SALIDA     'E'

/* colores de consola Windows*/
#define COLOR_NEGRO       0
#define COLOR_GRIS_OSC    8
#define COLOR_GRIS        7   /* color normal de la consola  */
#define COLOR_BLANCO     15
#define COLOR_VERDE_V    10   /* jugador P                   */
#define COLOR_AMARILLO_V 14   /* monedas M y llave K         */
#define COLOR_ROJO_V     12   /* puerta D                    */
#define COLOR_CIAN_V     11   /* salida E y titulos          */
#define COLOR_AZUL_V      9   /* bordes del HUD              */

/* prototipos de color */
void set_color   (int color);
void reset_color (void);

/* estructura del jugador */
typedef struct {
    int       fila;
    int       col;
    int       monedas;          
    int       pasos;           
    int       tiene_llave;      /* 1 si tiene llave                     */
    int       nivel;            /* nivel actual 1-3                     */
    long long puntaje;          /* puntaje acumulado  y que no se reinicia     */
} Jugador;

/* prototipos*/
void inicializar_jugador (Jugador *j, int fila_inicio,
                          int col_inicio, int nivel);
void iniciar_nivel        (int nivel, Jugador *j);
int  game_loop            (int nivel, Jugador *j);   /* 1=completado     0=quit */
void imprimir_viewport    (char mapa[][COLS_MAPA], const Jugador *j);
void imprimir_hud         (const Jugador *j, long long total_monedas);
void mostrar_resumen_nivel(int nivel, const Jugador *j,
                           long long total_monedas,
                           long long celdas_libres);
void limpiar_pantalla     (void);

/* prototipos p rutinas.asm  */
extern long long nasm_test          (void);

extern long long contar_caracteres  (const char *mapa,
                                     long long   total_celdas,
                                     char        objetivo);

extern long long validar_movimiento (const char *mapa,
                                     long long   cols,
                                     long long   nueva_fila,
                                     long long   nueva_col);

extern long long calcular_puntaje   (long long monedas,
                                     long long pasos,
                                     long long nivel);

extern long long detectar_objeto    (const char *mapa,
                                     long long   cols,
                                     long long   fila,
                                     long long   col,
                                     char        objetivo); /*  CORREGIDO F1*/

extern long long contar_celdas_libres(const char *mapa,
                                      long long   total_celdas);
 /* ---------- mapas accesibles desde main.c ---------- */
extern char mapa1[FILAS_MAPA][COLS_MAPA];
extern char mapa2[FILAS_MAPA][COLS_MAPA];
extern char mapa3[FILAS_MAPA][COLS_MAPA];

#endif /* JUEGO_H */