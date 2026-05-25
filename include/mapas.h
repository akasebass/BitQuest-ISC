#ifndef MAPAS_H
#define MAPAS_H

/* _________________________________________________________________
 *  mapas.h  Para las declaraciones externas de los 3 mapas 60x60
 *  Los mapas reales se definen en juego.c 
 *______________________________________________________________________ */

#include "juego.h"

/* Matrices estáticas de los tres niveles */
extern char mapa1[FILAS_MAPA][COLS_MAPA];
extern char mapa2[FILAS_MAPA][COLS_MAPA];
extern char mapa3[FILAS_MAPA][COLS_MAPA];

/* Posiciones de inicio del jugador por nivel */
extern int inicio_fila[3];
extern int inicio_col[3];

#endif /* MAPAS_H */