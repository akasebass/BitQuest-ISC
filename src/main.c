
#include <stdio.h>
#include "juego.h"

int main(void)
{
    long long resultado;
    Jugador   jugador;

    /*____________ Banner ______________ */
    printf("=============================================\n");
    printf("   BitQuest: Explorador de Matrices         \n");
    printf("        C + NASM 64 bits — Fase 1           \n");
    printf("=============================================\n\n");

    /* ___________ Prueba de enlace a NASM _____________ */
    resultado = nasm_test();
    printf("  [NASM] nasm_test() devolvio: %lld\n", resultado);

    if (resultado == 42) {
        printf("  [OK] Enlace C <-> NASM verificado correctamente.\n");
    } else {
        printf("  [ERROR] Valor inesperado. Revisa rutinas.asm.\n");
        return 1;
    }

    /* ____________________ Prueba de estructura Jugador ___________________________ */
    inicializar_jugador(&jugador, 1, 1, 1);
    printf("\n  [C] Jugador inicializado:\n");
    printf("      Pos=(%d,%d) | Nivel=%d | Monedas=%d | Pasos=%d\n",
           jugador.fila, jugador.col,
           jugador.nivel, jugador.monedas, jugador.pasos);

    /*____________________Prueba stub de nivel__________________________--*/
    printf("\n  [C] Iniciando nivel de prueba...\n");
    iniciar_nivel(1, &jugador);
    game_loop(1, &jugador);

    printf("\n=============================================\n");
    printf("   Fase 1 completada. Sistema base OK.      \n");
    printf("=============================================\n");

    return 0;
}