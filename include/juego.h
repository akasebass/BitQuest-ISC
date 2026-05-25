#ifndef JUEGO_H
#define JUEGO_H

 /*  Proyecto
   BitQuest: Explorador de Matrices con C y NASM
   juego.h Aqui se colocara: Estructuras, constantes y prototipos globales */


/* _________________ Dimensiones del mapa y viewport _____________*/
#define FILAS_MAPA      60
#define COLS_MAPA       60
#define VIEWPORT_FILAS  20
#define VIEWPORT_COLS   20

/* _________ Caracteres del juego _______________ */
#define CHAR_PARED      '#'
#define CHAR_LIBRE      '.'
#define CHAR_JUGADOR    'P'
#define CHAR_MONEDA     'M'
#define CHAR_LLAVE      'K'
#define CHAR_PUERTA     'D'
#define CHAR_SALIDA     'E'

/*_________________ Estructura de estado del jugador_______________ */
typedef struct {
    int fila;           /* Posición actual del jugador */
    int col;
    int monedas;        /* Monedas recolectadas en el nivel actual */
    int pasos;          /* Pasos totales dados en el nivel */
    int tiene_llave;    /* 1 si tiene la llave, 0 si no */
    int nivel;          /* Nivel actual (1, 2 o 3) */
    long long puntaje;  /* Puntaje acumulado total */
} Jugador;

/* ___________________ Prototipos para juego.c _________________*/
void inicializar_jugador(Jugador *j, int fila_inicio, int col_inicio, int nivel);
void iniciar_nivel(int nivel, Jugador *j);
void game_loop(int nivel, Jugador *j);
void limpiar_pantalla(void);

/* _________- Prototipos de rutinas.asm (declaradas extern)________________________-*/
extern long long nasm_test(void);

extern long long contar_caracteres(
    const char *mapa,
    long long   total_celdas,
    char        objetivo);          /* Caracter a contar (ej: 'M') */

extern long long validar_movimiento(
    const char *mapa,
    long long   cols,
    long long   nueva_fila,
    long long   nueva_col);         /* Retorna 1=válido, 0=bloqueado */

extern long long calcular_puntaje(
    long long monedas,
    long long pasos,
    long long nivel);

extern long long detectar_objeto(
    const char *mapa,
    long long   cols,
    long long   fila,
    long long   col,
    char        objetivo);           /* 1=encontrado, 0=no encontrado */
                                   

extern long long contar_celdas_libres(
    const char *mapa,
    long long   total_celdas);

#endif /* JUEGO_H */