;  rutinas.asm 
;  Fase 1:contiene nasm_test() como verificación  de enlace
;
;  Convención de llamada: Microsoft x64 (Windows)
;    Argumentos : RCX, RDX, R8, R9
;    Valor retorno : RAX
;    Registros a preservar: RBX, RBP, RDI, RSI, R12-R15


section .text

;  nasm_test: devuelve 42 para verificar enlace
;  long long nasm_test(void);
global nasm_test
nasm_test:
    mov     rax, 42         ; Valor de retorno
    ret

; ___________________________________________________________
;  contar_caracteres — STUB (Fase 4)
;  long long contar_caracteres(const char *mapa,
;                               long long total_celdas,
;                               char objetivo);
; _____________________________________________________________________
global contar_caracteres
contar_caracteres:
    xor     rax, rax        ; Devuelve 0 por ahora (stub)
    ret

; _____________________________________________________________
;  validar_movimiento — STUB (Fase 3)
;  long long validar_movimiento(const char *mapa,
;                                long long cols,
;                                long long nueva_fila,
;                                long long nueva_col);
; _____________________________________________________________
global validar_movimiento
validar_movimiento:
    mov     rax, 1          ; Siempre valido por ahora (stub)
    ret

;_______________________________________________________________
;  calcular_puntaje — STUB 
;  long long calcular_puntaje(long long monedas,
;                              long long pasos,
;                              long long nivel);
; _______________________________________________________________
global calcular_puntaje
calcular_puntaje:
    xor     rax, rax        ; Devuelve 0 por ahora (stub)
    ret

; _______________________________________________________________
;  detectar_objeto — STUB (Fase 3)
;  long long detectar_objeto(const char *mapa,   > RCX
;                             long long cols,    > RDX
;                             long long fila,  > R8
;                             long long col,   > R9
;                             char objetivo);  > [RSP+32] (5to arg en stack)
;  Retorna 1 si el carácter objetivo está en [fila][col], 0 si no
; ---------------------------------------------------------
global detectar_objeto
detectar_objeto:
    xor     rax, rax        ; 0 = no encontrado (stub)
    ret
; ___________________________________________________________
;  contar_celdas_libres — STUB
;  long long contar_celdas_libres(const char *mapa,
;                                  long long total_celdas);
; _________________________________________________________________
global contar_celdas_libres
contar_celdas_libres:
    xor     rax, rax        ; Devuelve 0 por ahora (stub)
    ret