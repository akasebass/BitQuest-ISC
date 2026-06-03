=========================================================
  BitQuest: Explorador de Matrices con C y NASM
  Lenguaje Ensamblador — Ingenieria en Sistemas Computacionales
  Universidad Autonoma de Aguascalientes
=========================================================

DESCRIPCION DEL PROYECTO
-----------
Videojuego de laberinto en consola desarrollado con
programacion hibrida: C + NASM de 64 bits.

El jugador debe de recorrer mapas de 60x60, pero solo ve una
ventana de 20x20. Debe recolectar monedas, encontrar
la llave, abrir la puerta y llegar a la salida.

REQUISITOS
----------
- NASM 2.16 o superior
- GCC (MinGW-w64) para Windows 64 bits
- Sistema operativo Windows

COMO COMPILAR
-------------
Opcion 1 (recomendada): doble clic en build.bat

Opcion 2 (manual desde CMD):
  nasm -f win64 src\rutinas.asm -o obj\rutinas.obj
  gcc -c src\main.c  -Iinclude -Wall -Wextra -o obj\main.o
  gcc -c src\juego.c -Iinclude -Wall -Wextra -o obj\juego.o
  gcc obj\main.o obj\juego.o obj\rutinas.obj -o BitQuest.exe

COMO EJECUTAR
-------------
Desde CMD:
  BitQuest.exe

O doble clic en BitQuest.exe

CONTROLES
---------
  W → mover arriba
  A → mover izquierda
  S → mover abajo
  D → mover derecha
  Q → salir del juego

ELEMENTOS DEL MAPA
------------------
  # → pared (no se puede pasar)
  . → camino libre
  P → jugador (tu posicion)
  M → moneda  (recolectable)
  K → llave   (necesaria pa abrir la puerta)
  D → puerta  (se abre con la llave)
  E → salida  (termina el nivel)

FUNCIONES NASM IMPLEMENTADAS
-----------------------------
1. contar_caracteres  → cuenta monedas en el mapa
2. validar_movimiento → verifica si la celda no es pared
3. calcular_puntaje   → formula: monedas*100+nivel*500-pasos*2
4. detectar_objeto    → detecta que objeto hay en una celda
5. contar_celdas_libres → cuenta espacios libres del mapa

ESTRUCTURA DEL PROYECTO
-----------------------
BitQuest/
  src/
    main.c      → punto de entrada y flujo de niveles
    juego.c     → logica del juego y mapas 60x60
    rutinas.asm → las 5 funciones obligatorias en NASM
  include/
    juego.h     → estructuras y prototipos
    mapas.h     → declaracion de los mapas
  obj/          → archivos objeto (los genera build.bat)
  build.bat     → script de compilacion
  README.txt    → este archivo

REPOSITORIO
-----------
https://github.com/TU_USUARIO/BitQuest-ISC

=========================================================