/* _____________________________________________________________
 ********impleemntar el mapa 60x60 y viewport 20x20 y game loop
 *________________________________________________________________*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>     
#include "juego.h"
#include "mapas.h"
#include <windows.h> 

/*definir mapa 60x60*/
char mapa1[FILAS_MAPA][COLS_MAPA];
char mapa2[FILAS_MAPA][COLS_MAPA];
char mapa3[FILAS_MAPA][COLS_MAPA];

int inicio_fila[3] = {1, 1, 1};
int inicio_col[3]  = {1, 1, 1};


/* ..............................................................
   MAPA 1  —  nivel 1 laberinto basic     60×60
 
    ******************** I MPORTANTE ***************************
    leyenda de items
     M = Moneda 18 en total
     K = Llave  en zona centro       fila 35
     D = Puerta fila 57, col 50 — bloquea acceso a salida
     E = Salida fila 57, col 57
 
   para construirlo
     1 rellenar todo con '#'
     2 luego abrir corredores horizontales y verticales
     3 y colocar items en celdas accesibles
  ................................................................. */
static void construir_mapa1(void)
{
    int f, c;

    /* paso 1       todo paredes  */
    for (f = 0; f < FILAS_MAPA; f++)
        for (c = 0; c < COLS_MAPA; c++)
            mapa1[f][c] = '#';

    /* paso 2a corredores de borde */
    /* fila 1 (superior) y col 1 (izquierda)           acceso global */
    for (c = 1; c < 59; c++) mapa1[1][c]  = '.';
    for (f = 1; f < 59; f++) mapa1[f][1]  = '.';
    /* Col 58 (derecha) solo hasta fila 40            el sector de salida quedaraaa aislado */
    for (f = 1; f <= 40; f++) mapa1[f][58] = '.';

    /* paso 2b corredores horizontales INTERIORES*/
    /* zona norte       filas 1-18*/
    for (c =  1; c <= 30; c++) mapa1[ 5][c] = '.';
    for (c = 10; c <= 58; c++) mapa1[ 9][c] = '.';
    for (c =  1; c <= 50; c++) mapa1[13][c] = '.';
    for (c = 15; c <= 58; c++) mapa1[17][c] = '.';

    /* zona centro       filas 19-39*/
    for (c =  1; c < 59; c++)  mapa1[19][c] = '.'; /* separador completo */
    for (c =  1; c <= 35; c++) mapa1[23][c] = '.';
    for (c = 25; c <= 58; c++) mapa1[27][c] = '.';
    for (c =  1; c <= 49; c++) mapa1[31][c] = '.';
    for (c = 10; c <= 49; c++) mapa1[35][c] = '.';

    /* zona sur (filas 39-57)         todos paran en la col 49 o menos */
    for (c =  1; c < 59; c++)  mapa1[39][c] = '.'; /* separador completo */
    for (c =  1; c <= 40; c++) mapa1[43][c] = '.';
    for (c = 20; c <= 49; c++) mapa1[47][c] = '.';
    for (c =  1; c <= 49; c++) mapa1[51][c] = '.';
    for (c =  5; c <= 49; c++) mapa1[55][c] = '.';
    /*fila 57      izquierda de la puerta */
    for (c =  1; c <= 49; c++) mapa1[57][c] = '.';
    /* fila 57        derecha de la puerta (zona de salida) */
    for (c = 51; c <= 57; c++) mapa1[57][c] = '.';

    /* paso 2c            corredores VERTICALES INTERIORES */
    /*zona norte */
    for (f =  1; f <=  9; f++) mapa1[f][10] = '.';
    for (f =  5; f <= 19; f++) mapa1[f][20] = '.';
    for (f =  1; f <= 13; f++) mapa1[f][30] = '.';
    for (f =  9; f <= 19; f++) mapa1[f][40] = '.';
    for (f =  1; f <= 17; f++) mapa1[f][50] = '.';
    for (f = 13; f <= 19; f++) mapa1[f][55] = '.';

    /* zona centro */
    for (f = 19; f <= 27; f++) mapa1[f][ 5] = '.';
    for (f = 19; f <= 31; f++) mapa1[f][15] = '.';
    for (f = 23; f <= 39; f++) mapa1[f][25] = '.';
    for (f = 27; f <= 39; f++) mapa1[f][35] = '.';
    for (f = 19; f <= 35; f++) mapa1[f][45] = '.';
    for (f = 31; f <= 39; f++) mapa1[f][55] = '.';

    /* zona sur */
    for (f = 39; f <= 51; f++) mapa1[f][10] = '.';
    for (f = 43; f <= 57; f++) mapa1[f][20] = '.';
    for (f = 39; f <= 55; f++) mapa1[f][30] = '.';
    for (f = 47; f <= 57; f++) mapa1[f][40] = '.';
    for (f = 39; f <= 47; f++) mapa1[f][50] = '.';
    for (f = 51; f <= 57; f++) mapa1[f][ 5] = '.';

    /* paso 3           colocar los items */
    /* 18 monedas de manera que esten distribuidas en celdas que sean accesibles */
    mapa1[ 1][ 5] = 'M'; mapa1[ 1][15] = 'M'; mapa1[ 1][25] = 'M';
    mapa1[ 1][35] = 'M'; mapa1[ 1][45] = 'M'; mapa1[ 1][55] = 'M';
    mapa1[ 5][10] = 'M'; mapa1[ 9][40] = 'M'; mapa1[13][30] = 'M';
    mapa1[17][50] = 'M'; mapa1[23][15] = 'M'; mapa1[27][45] = 'M';
    mapa1[31][25] = 'M'; mapa1[35][10] = 'M'; mapa1[39][30] = 'M';
    mapa1[43][20] = 'M'; mapa1[47][35] = 'M'; mapa1[51][45] = 'M';

    /* llave === fila 35 es corredor cols 10-49       col 35 tambien es corredor */
    mapa1[35][35] = 'K';

    /* puerta == el col 50 en fila 57 estaba como #          ahora es D */
    mapa1[57][50] = 'D';

    /* salida ====dentro del corredor derecho de la puerta */
    mapa1[57][57] = 'E';
}

/* ................................................................
   MAPA 2    Nivel 2 laberinto INTERMERDIO      60×60
   corredores desplazados y
  más monedas (20) prox fase :((
 * ............................................................*/
static void construir_mapa2(void)
{
    int f, c;

    for (f = 0; f < FILAS_MAPA; f++)
        for (c = 0; c < COLS_MAPA; c++)
            mapa2[f][c] = '#';

    /* p bordes */
    for (c = 1; c < 59; c++) mapa2[ 1][c] = '.';
    for (f = 1; f < 59; f++) mapa2[f][ 1] = '.';
    for (f = 1; f <= 42; f++) mapa2[f][58] = '.';

    /* corredores horizontales */
    for (c =  1; c <= 40; c++) mapa2[ 4][c] = '.';
    for (c = 12; c <= 58; c++) mapa2[ 8][c] = '.';
    for (c =  1; c <= 55; c++) mapa2[12][c] = '.';
    for (c =  8; c <= 58; c++) mapa2[16][c] = '.';
    for (c =  1; c < 59;  c++) mapa2[20][c] = '.'; /* separador */
    for (c =  1; c <= 38; c++) mapa2[25][c] = '.';
    for (c = 22; c <= 58; c++) mapa2[29][c] = '.';
    for (c =  1; c <= 49; c++) mapa2[33][c] = '.';
    for (c = 12; c <= 49; c++) mapa2[37][c] = '.';
    for (c =  1; c < 59;  c++) mapa2[40][c] = '.'; /* separador */
    for (c =  1; c <= 45; c++) mapa2[44][c] = '.';
    for (c = 18; c <= 49; c++) mapa2[48][c] = '.';
    for (c =  1; c <= 49; c++) mapa2[52][c] = '.';
    for (c =  6; c <= 49; c++) mapa2[56][c] = '.';
    for (c =  1; c <= 49; c++) mapa2[57][c] = '.';  /* antes puerta */
    for (c = 51; c <= 57; c++) mapa2[57][c] = '.';  /* tras puerta  */

    /*cCorredores verticales */
    for (f =  1; f <=  8; f++) mapa2[f][12] = '.';
    for (f =  4; f <= 20; f++) mapa2[f][22] = '.';
    for (f =  1; f <= 12; f++) mapa2[f][32] = '.';
    for (f =  8; f <= 20; f++) mapa2[f][42] = '.';
    for (f =  1; f <= 16; f++) mapa2[f][52] = '.';
    for (f = 20; f <= 29; f++) mapa2[f][ 7] = '.';
    for (f = 20; f <= 33; f++) mapa2[f][17] = '.';
    for (f = 25; f <= 40; f++) mapa2[f][28] = '.';
    for (f = 29; f <= 40; f++) mapa2[f][38] = '.';
    for (f = 20; f <= 37; f++) mapa2[f][48] = '.';
    for (f = 33; f <= 40; f++) mapa2[f][56] = '.';
    for (f = 40; f <= 52; f++) mapa2[f][12] = '.';
    for (f = 44; f <= 57; f++) mapa2[f][22] = '.';
    for (f = 40; f <= 56; f++) mapa2[f][32] = '.';
    for (f = 48; f <= 57; f++) mapa2[f][42] = '.';
    for (f = 40; f <= 48; f++) mapa2[f][52] = '.';
    for (f = 52; f <= 57; f++) mapa2[f][ 6] = '.';

    /* 20 monedas */
    mapa2[ 1][ 8] = 'M'; mapa2[ 1][18] = 'M'; mapa2[ 1][28] = 'M';
    mapa2[ 1][38] = 'M'; mapa2[ 1][48] = 'M'; mapa2[ 1][56] = 'M';
    mapa2[ 4][12] = 'M'; mapa2[ 8][42] = 'M'; mapa2[12][32] = 'M';
    mapa2[16][52] = 'M'; mapa2[25][17] = 'M'; mapa2[29][48] = 'M';
    mapa2[33][28] = 'M'; mapa2[37][12] = 'M'; mapa2[40][38] = 'M';
    mapa2[44][22] = 'M'; mapa2[48][32] = 'M'; mapa2[52][42] = 'M';
    mapa2[56][12] = 'M'; mapa2[52][ 6] = 'M';

    mapa2[37][38] = 'K'; /* llave */
    mapa2[57][50] = 'D'; /*puerta */
    mapa2[57][57] = 'E'; /* salida */
}

/* .......................................................
   MAPA 3   nivel 3 laberinto AVANZADO          60×60
   con corredores mas estrechos y zigzagueantes
   22 monedas             igual prox fase :D
 * ............................................................... */
static void construir_mapa3(void)
{
    int f, c;

    for (f = 0; f < FILAS_MAPA; f++)
        for (c = 0; c < COLS_MAPA; c++)
            mapa3[f][c] = '#';

    /* bordes */
    for (c = 1; c < 59; c++) mapa3[ 1][c] = '.';
    for (f = 1; f < 59; f++) mapa3[f][ 1] = '.';
    for (f = 1; f <= 38; f++) mapa3[f][58] = '.';

    /* corredores horizontales  pero con el  diseño en zigzag */
    for (c =  1; c <= 25; c++) mapa3[ 3][c] = '.';
    for (c = 18; c <= 58; c++) mapa3[ 6][c] = '.';
    for (c =  1; c <= 45; c++) mapa3[10][c] = '.';
    for (c = 30; c <= 58; c++) mapa3[14][c] = '.';
    for (c =  1; c <= 58; c++) mapa3[18][c] = '.'; /*  separador */
    for (c =  1; c <= 30; c++) mapa3[22][c] = '.';
    for (c = 20; c <= 58; c++) mapa3[26][c] = '.';
    for (c =  1; c <= 49; c++) mapa3[30][c] = '.';
    for (c = 10; c <= 49; c++) mapa3[34][c] = '.';
    for (c =  1; c <= 58; c++) mapa3[38][c] = '.'; /*separador */
    for (c =  1; c <= 35; c++) mapa3[42][c] = '.';
    for (c = 25; c <= 49; c++) mapa3[46][c] = '.';
    for (c =  1; c <= 49; c++) mapa3[50][c] = '.';
    for (c =  4; c <= 49; c++) mapa3[54][c] = '.';
    for (c =  1; c <= 49; c++) mapa3[57][c] = '.';  /*antes puerta */
    for (c = 51; c <= 57; c++) mapa3[57][c] = '.';  /*tras puerta  */

    /* corredores verticales */
    for (f =  1; f <=  6; f++) mapa3[f][18] = '.';
    for (f =  3; f <= 18; f++) mapa3[f][25] = '.';
    for (f =  6; f <= 14; f++) mapa3[f][35] = '.';
    for (f = 10; f <= 18; f++) mapa3[f][45] = '.';
    for (f =  1; f <= 18; f++) mapa3[f][55] = '.';
    for (f = 18; f <= 26; f++) mapa3[f][ 8] = '.';
    for (f = 18; f <= 30; f++) mapa3[f][18] = '.';
    for (f = 22; f <= 38; f++) mapa3[f][28] = '.';
    for (f = 26; f <= 38; f++) mapa3[f][38] = '.';
    for (f = 18; f <= 34; f++) mapa3[f][48] = '.';
    for (f = 30; f <= 38; f++) mapa3[f][56] = '.';
    for (f = 38; f <= 50; f++) mapa3[f][10] = '.';
    for (f = 42; f <= 57; f++) mapa3[f][22] = '.';
    for (f = 38; f <= 54; f++) mapa3[f][32] = '.';
    for (f = 46; f <= 57; f++) mapa3[f][42] = '.';
    for (f = 38; f <= 46; f++) mapa3[f][52] = '.';
    for (f = 50; f <= 57; f++) mapa3[f][ 4] = '.';

    /* las 22 monedas */
    mapa3[ 1][ 6] = 'M'; mapa3[ 1][16] = 'M'; mapa3[ 1][26] = 'M';
    mapa3[ 1][36] = 'M'; mapa3[ 1][46] = 'M'; mapa3[ 1][55] = 'M';
    mapa3[ 3][18] = 'M'; mapa3[ 6][35] = 'M'; mapa3[10][25] = 'M';
    mapa3[14][45] = 'M'; mapa3[18][55] = 'M'; mapa3[22][18] = 'M';
    mapa3[26][38] = 'M'; mapa3[30][28] = 'M'; mapa3[34][10] = 'M';
    mapa3[38][48] = 'M'; mapa3[42][22] = 'M'; mapa3[46][32] = 'M';
    mapa3[50][42] = 'M'; mapa3[54][ 4] = 'M'; mapa3[50][10] = 'M';
    mapa3[57][25] = 'M';

    mapa3[34][38] = 'K'; /* llave pero en interseccion de corredores */
    mapa3[57][50] = 'D'; /* puerta */
    mapa3[57][57] = 'E'; /* salida */
}

/* **************
   INICIALIZACIÓN
 * ******************/
void inicializar_jugador(Jugador *j, int fila_inicio,
                         int col_inicio, int nivel)
{
    j->fila        = fila_inicio;
    j->col         = col_inicio;
    j->monedas     = 0;
    j->pasos       = 0;
    j->tiene_llave = 0;
    j->nivel       = nivel;
    /* j->        puntaje NO se toca aqui                    se acumula entre niveles */
}

void iniciar_nivel(int nivel, Jugador *j)
{
    switch (nivel) {
        case 1: construir_mapa1(); break;
        case 2: construir_mapa2(); break;
        default: construir_mapa3(); break;
    }
    /* el mapa ya no guardara P q e la posicion del jugador
       esta en el struct y ademas se dibuja en imprimir_viewport */
    inicializar_jugador(j, inicio_fila[nivel-1],
                           inicio_col[nivel-1], nivel);
}

/* ****************************
  UTILIDADES DE PANTALLA
 ************************* */
void limpiar_pantalla(void)
{
    system("cls");
}

/* ____________________________________________
   set_color    cambia el color del texto
   reset_color  regresa al color normal
   ____________________________________________ */
void set_color(int color)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, (WORD)color);
}

void reset_color(void)
{
    set_color(COLOR_GRIS);  /* gris = color normal de cmd */
}

/* ---------------------------------------------------------
  imprimir_hud — cabecera de informacion durante el juego
 * --------------------------------------------------------- */
void imprimir_hud(const Jugador *j, long long total_monedas)
{
    set_color(COLOR_AZUL_V);
    printf("+------------------------------------------+\n");
    printf("|");

    set_color(COLOR_CIAN_V);
    printf("  BitQuest");
    set_color(COLOR_GRIS);
    printf("            Nivel : ");
    set_color(COLOR_AMARILLO_V);
    printf("%d", j->nivel);
    set_color(COLOR_AZUL_V);
    printf("            |\n|");

    set_color(COLOR_GRIS);
    printf("  Monedas : ");
    set_color(COLOR_AMARILLO_V);
    printf("%3d / %-3lld", j->monedas, total_monedas);
    set_color(COLOR_GRIS);
    printf("    Pasos : ");
    set_color(COLOR_BLANCO);
    printf("%-6d", j->pasos);
    set_color(COLOR_AZUL_V);
    printf("   |\n|");

    set_color(COLOR_GRIS);
    printf("  Llave   : ");
    if (j->tiene_llave) { set_color(COLOR_VERDE_V);  printf("SI "); }
    else                { set_color(COLOR_ROJO_V);   printf("No "); }
    set_color(COLOR_GRIS);
    printf("          Puntaje: ");
    set_color(COLOR_CIAN_V);
    printf("%-6lld", j->puntaje);
    set_color(COLOR_AZUL_V);
    printf("  |\n");
    printf("+------------------------------------------+\n");

    reset_color();
}

/* ---------------------------------------------------------
   imprimir_viewport  q es ventana dinamica 20×20
 
   algoritmo...
     1 calcular la esquina superior-izquierda de la camara centrando al jugador
     2 hya que ajustar si la camara sale del mapa      clamp
     3  imprimir exactamente VIEWPORT_FILAS × VIEWPORT_COLS
        caracteres = si la celda coincide con el jugador
        imprimir P en su lugar
  --------------------------------------------------------- */
void imprimir_viewport(char mapa[][COLS_MAPA], const Jugador *j)
{
    int cam_f = j->fila - VIEWPORT_FILAS / 2;
    int cam_c = j->col  - VIEWPORT_COLS  / 2;

    /* clamp superior/izquierdo */
    if (cam_f < 0) cam_f = 0;
    if (cam_c < 0) cam_c = 0;

    /* clamp inferior/derecho */
    if (cam_f + VIEWPORT_FILAS > FILAS_MAPA)
        cam_f = FILAS_MAPA - VIEWPORT_FILAS;
    if (cam_c + VIEWPORT_COLS  > COLS_MAPA)
        cam_c = COLS_MAPA  - VIEWPORT_COLS;

    /* ...........................aqui hay que dibujar la ventana..................... */
    int f, c;
    for (f = cam_f; f < cam_f + VIEWPORT_FILAS; f++) {
        putchar(' '); putchar(' ');          /* para margen izquierdo */
        for (c = cam_c; c < cam_c + VIEWPORT_COLS; c++) {
            /* si esta celda es donde esta el jugador se tienw que dibujar P *************** */
            if (f == j->fila && c == j->col) {
                set_color(COLOR_VERDE_V);
                putchar(CHAR_JUGADOR);
            } else {
                char ch = mapa[f][c];
                switch (ch) {
                    case '#': set_color(COLOR_GRIS_OSC);   break; /* paredes → gris oscuro  */
                    case 'M': set_color(COLOR_AMARILLO_V); break; /* monedas → amarillo      */
                    case 'K': set_color(COLOR_AMARILLO_V); break; /* llave   → amarillo      */
                    case 'D': set_color(COLOR_ROJO_V);     break; /* puerta  → rojo          */
                    case 'E': set_color(COLOR_CIAN_V);     break; /* salida  → cian          */
                    default:  set_color(COLOR_GRIS);       break; /* camino  → gris normal   */
                }
                putchar(ch);
            }
        }
        reset_color();
        putchar('\n');
    }
    reset_color();
}

/* _______________________________________________
   resumen al final de cada nivel
   ahora tambien muestra las celdas libres
   q las conto nasm con contar_celdas_libres
   _______________________________________________ */
void mostrar_resumen_nivel(int nivel, const Jugador *j,
                            long long total_monedas,
                            long long celdas_libres)
{
    limpiar_pantalla();
    printf("\n");
    printf("  =================================\n");
    printf("    Nivel %d Completado!\n", nivel);
    printf("  =================================\n");
    printf("  Monedas recolectadas : %d / %lld\n",
           j->monedas, total_monedas);
    printf("  Pasos realizados     : %d\n",   j->pasos);
    printf("  Celdas libres mapa   : %lld\n", celdas_libres);
    printf("  Puntaje del nivel    : %lld\n", j->puntaje);
    printf("  =================================\n\n");
    printf("  Presione cualquier tecla para continuar...\n");
    _getch();
}

/* =========================================================
   game_loop fase 4

   
   - contar monedas ya no es en c, porque ahora lo hace nasm pero con contar_caracteres
   - contar_celdas_libres tmb con nasm para mostrar info
   - calcular_puntaje sigue en nasm pero ahora devuelve
     el puntaje de verdad con la formula:
     puntaje = monedas*100 + nivel*500 - pasos*2

   retorna 1 si se paso el nivel, 0 para salir
   ========================================================= */
int game_loop(int nivel, Jugador *j)
{
    char (*mapa)[COLS_MAPA];

    /* elejir el mapa q toca */
    switch (nivel) {
        case 1:  mapa = mapa1; break;
        case 2:  mapa = mapa2; break;
        default: mapa = mapa3; break;
    }

    /* __________________________________________________
       NASM: contar_caracteres
       aqui es donde ya no se hace en c como antes
       ahora nasm recorre los 3600 bytes del mapa
       y cuenta cuantas M hay, sin hardcodear nada
       __________________________________________________ */
    long long total_monedas = contar_caracteres(
        (const char *)mapa,
        (long long)(FILAS_MAPA * COLS_MAPA),
        CHAR_MONEDA);

    /* __________________________________________________
       NASM: contar_celdas_libres
       cuenta los . del mapa para poder mostrar al jugador
       cuanto espacio libre hay en el nivel
       __________________________________________________ */
    long long celdas_libres = contar_celdas_libres(
        (const char *)mapa,
        (long long)(FILAS_MAPA * COLS_MAPA));

    /* mostrar info del nivel antes de empezar */
    limpiar_pantalla();
    printf("\n  Preparando nivel %d...\n", nivel);
    printf("  Monedas en el mapa  : %lld  (contadas por nasm)\n",
           total_monedas);
    printf("  Celdas libres       : %lld  (contadas por nasm)\n",
           celdas_libres);
    printf("  Formula de puntaje  : monedas*100 + nivel*500 - pasos*2\n\n\n");
    printf("\n  Presione cualquier tecla para empezar...\n");
    _getch();

    /* ============================================================
       bucle principal del juego
       ============================================================ */
    while (1) {
        limpiar_pantalla();
        imprimir_hud(j, total_monedas);
        imprimir_viewport(mapa, j);
        printf("\n  [W/A/S/D] Mover   [Q] Salir\n");

        char tecla = (char)_getch();

        /* calcular a donde se quiere mover */
        int nf = j->fila;
        int nc = j->col;

        switch (tecla) {
            case 'w': case 'W': nf--; break;
            case 's': case 'S': nf++; break;
            case 'a': case 'A': nc--; break;
            case 'd': case 'D': nc++; break;
            case 'q': case 'Q': return 0;
            default:  continue;
        }

        /* que no se salga del mapa */
        if (nf < 0 || nf >= FILAS_MAPA ||
            nc < 0 || nc >= COLS_MAPA)
            continue;

        /* _______________________________________________________
           paso 1   nasm: validar_movimiento
           si es pared se bloquea y se repite el loop
           _______________________________________________________ */
        long long valido = validar_movimiento(
            (const char *)mapa,
            (long long)COLS_MAPA,
            (long long)nf,
            (long long)nc);

        if (!valido)
            continue;   /* choco con pared, ni se mueve */

        /* _______________________________________________________
           paso 2   nasm: detectar_objeto (puerta)
           si hay puerta y no trae llave se bloquea con aviso
           si trae llave se abre la puerta y se puede pasar
           _______________________________________________________ */
        long long es_puerta = detectar_objeto(
            (const char *)mapa,
            (long long)COLS_MAPA,
            (long long)nf,
            (long long)nc,
            CHAR_PUERTA);

        if (es_puerta) {
            if (!j->tiene_llave) {
                /* sin llave -> se muestra aviso y se bloquea */
                limpiar_pantalla();
                imprimir_hud(j, total_monedas);
                imprimir_viewport(mapa, j);
                printf("\n  ** Necesita la llave [K] para"
                       " abrir la puerta [D] **\n\n");
                printf("  Presione cualquier tecla...\n");
                _getch();
                continue;
            }
            /* trae llave → puerta desaparece */
            mapa[nf][nc] = CHAR_LIBRE;
        }

        /* _______________________________________________________
           paso 3    actualizar la posicion del jugador
           _______________________________________________________ */
        j->fila = nf;
        j->col  = nc;
        j->pasos++;

        /* _______________________________________________________
           paso 4   nasm: detectar_objeto para los demas objetos
           a) moneda > recolectar y quitar del mapa
           b) llave  > guardar y quitar del mapa
           c) salida > calcular puntaje y terminar nivel
           _______________________________________________________ */

        /* a) agarro moneda? */
        if (detectar_objeto((const char *)mapa,
                            (long long)COLS_MAPA,
                            (long long)j->fila,
                            (long long)j->col,
                            CHAR_MONEDA)) {
            j->monedas++;
            mapa[j->fila][j->col] = CHAR_LIBRE; /* quitar la M */
        }

        /* b) agarro la llave? */
        else if (detectar_objeto((const char *)mapa,
                                 (long long)COLS_MAPA,
                                 (long long)j->fila,
                                 (long long)j->col,
                                 CHAR_LLAVE)) {
            j->tiene_llave        = 1;
            mapa[j->fila][j->col] = CHAR_LIBRE; /* quitar la K */

            limpiar_pantalla();
            imprimir_hud(j, total_monedas);
            imprimir_viewport(mapa, j);
            printf("\n  ** Llave recogida, ya puedes abrir"
                   " la puerta [D] **\n\n");
            printf("  Presione cualquier tecla...\n");
            _getch();
        }

        /* c) llego a la salida? */
        else if (detectar_objeto((const char *)mapa,
                                 (long long)COLS_MAPA,
                                 (long long)j->fila,
                                 (long long)j->col,
                                 CHAR_SALIDA)) {

            /* __________________________________________________
               NASM: calcular_puntaje
               formula: monedas*100 + nivel*500 - pasos*2
               ya no devuelve 0 como en la fase 3, ahora
               de verdad calcula con la formula en ensamblador
               __________________________________________________ */
            j->puntaje += calcular_puntaje(
                (long long)j->monedas,
                (long long)j->pasos,
                (long long)j->nivel);

            mostrar_resumen_nivel(nivel, j,
                                  total_monedas, celdas_libres);
            return 1;  /* nivel completado */
        }

    } /* fin while */
}