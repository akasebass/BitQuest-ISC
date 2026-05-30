
;  rutinas.asm    BitQuest
;  fase 4  ya estan las 5 funciones implementadas 
;  convencion microsoft x64 windows
;    arg 1  rcx   arg 2  rdx
;    arg 3  r8    arg 4  r9
;    arg 5  [rsp+40]  dentro del callee
;    retorno  rax
;    volatiles que no hay que guardar: rax rcx rdx r8 r9 r10 r11
;_____________________________________________________________

section .text

; ---------------------------------------------------------
;  nasm_test   para verificar que el enlace siga funcionando
; ---------------------------------------------------------
global nasm_test
nasm_test:
    mov     rax, 42
    ret

; _________________________________________________________
;  FUNCION 1    contar_caracteres     *** ya implementada ***
;
;  para que sirve:
;    recorre todo el mapa como si fuera un arreglo plano
;    y cuenta cuantas veces aparece el caracter objetivo
;    principalmente se usa pa saber cuantas monedas hay
;    en el nivel sin hardcodear el numero
;
;  prototipo en c:
;    long long contar_caracteres(
;        const char *mapa,         rcx
;        long long   total_celdas  rdx
;        char        objetivo);    r8b   (byte bajo de r8)
;
;  retorna: cuantas veces aparece el caracter en el mapa
;
;  algoritmo:
;    rax = contador de coincidencias (empieza en 0
;    r9  = indice actual (empieza en 0
;    loop: si mapa[r9] == objetivo → rax++
;          r9++  hasta que r9 >= total_celdas
; =========================================================
global contar_caracteres
contar_caracteres:
    xor     rax, rax        ; contador = 0
    xor     r9,  r9         ; indice   = 0
    test    rdx, rdx        ; si total_celdas es 0 ni entramos
    jz      .fin_contar

.loop_contar:
    cmp     r9, rdx         ; si indice >= total_celdas → salir
    jge     .fin_contar

    movzx   r10d, byte [rcx + r9]   ; r10b = mapa[indice]
    cmp     r10b, r8b               
    jne     .siguiente_celda        ; no coincide → siguiente

    inc     rax                     ; si coincide → contador++

.siguiente_celda:
    inc     r9                      ; indice++
    jmp     .loop_contar

.fin_contar:
    ret                     ; rax = total de coincidencias

; =========================================================
;  FUNCION 2    validar_movimiento    *** ya implementada *****
;
;  checa que la celda destino no sea pared ('#') para saber si el jugador se puede mover ahí o no
;
;  long long validar_movimiento(
;      const char *mapa,        rcx
;      long long   cols,        rdx
;      long long   nueva_fila,  r8
;      long long   nueva_col);  r9
;
;  retorna: 1 = se puede mover    0 = pared bloquea
; =========================================================
global validar_movimiento
validar_movimiento:
    ; calcular indice lineal:  fila * cols + col
    mov     rax, r8         ; rax = nueva_fila
    imul    rax, rdx        ; rax = nueva_fila * cols
    add     rax, r9         ; rax = indice final

    movzx   r10d, byte [rcx + rax]  ; r10b = caracter en esa celda

    cmp     r10b, '#'       ; es pared?
    je      .es_pared

    mov     rax, 1          ; no es pared > valido
    ret

.es_pared:
    xor     rax, rax        ; es pared > bloqueado
    ret

; =========================================================
;  FUNCION 3    calcular_puntaje      *** ya implementada ***
;
;  calcula el puntaje del jugador con esta formula
;    puntaje = (monedas * 100) + (nivel * 500) - (pasos * 2)
;    si sale negativo se devuelve 0
;
;  por que esta formula????
;    . recompensar monedas recolectadas
;    . dar bonus por llegar a niveles mas avanzados
;    . y penalizar pasos de mas paea q no se ande paseando
;
;  long long calcular_puntaje(
;      long long monedas,  rcx
;      long long pasos,    rdx
;      long long nivel);   r8
;
;  retorna: puntaje calculado     minimo 0
; =========================================================
global calcular_puntaje
calcular_puntaje:
    ; --- parte 1: monedas * 100 ---
    mov     rax, rcx        ; rax = monedas
    imul    rax, 100        ; rax = monedas * 100

    ; --- parte 2: restar pasos * 2 ---
    mov     r10, rdx        ; r10 = pasos
    imul    r10, 2          ; r10 = pasos * 2
    sub     rax, r10        ; rax -= pasos * 2

    ; --- parte 3: sumar bonus de nivel * 500 ---
    mov     r10, r8         ; r10 = nivel
    imul    r10, 500        ; r10 = nivel * 500
    add     rax, r10        ; rax += nivel * 500

    ; --- si quedo negativo devolver 0 ---
    test    rax, rax        ; checar el signo
    jns     .puntaje_ok     ; si es positivo esta bien
    xor     rax, rax        ; si es negativo → 0

.puntaje_ok:
    ret                     ; rax = puntaje final

; =========================================================
;  FUNCION 4    detectar_objeto       *** ya implementada ***
;
;  busca un caracter especifico en una celda del mapa
;
;  long long detectar_objeto(
;      const char *mapa,    → rcx
;      long long   cols,    → rdx
;      long long   fila,    → r8
;      long long   col,     → r9
;      char        objetivo → [rsp+40])
;
;  retorna: 1 si lo encontro    0 si no estaba
;
;  ojo con el 5 argumento:
;    en microsoft x64 cuando entras al callee el stack es:
;      [rsp+ 0] = direccion de retorno
;      [rsp+ 8] = shadow rcx
;      [rsp+16] = shadow rdx
;      [rsp+24] = shadow r8
;      [rsp+32] = shadow r9
;      [rsp+40] = 5 arg  (objetivo)   ← aqui esta
; =========================================================
global detectar_objeto
detectar_objeto:
    ; indice = fila * cols + col
    mov     rax, r8         ; rax = fila
    imul    rax, rdx        ; rax = fila * cols
    add     rax, r9         ; rax = indice

    movzx   r10d, byte [rcx + rax]   ; r10b = celda del mapa
    movzx   r11d, byte [rsp + 40]    ; r11b = objetivo (5 arg)

    cmp     r10b, r11b      ; son iguales?
    je      .si_lo_encontro

    xor     rax, rax        ; no coincide → 0
    ret

.si_lo_encontro:
    mov     rax, 1          ; sí coincide → 1
    ret

; =========================================================
;  FUNCION 5    contar_celdas_libres  **** ya implementada ***
;
;  recorre el mapa y cuenta cuantas celdas son .
;  sirve pa practicar recorrido de arreglos en nasm
;  y pa mostrar info del nivel al jugador
;
;  long long contar_celdas_libres(
;      const char *mapa,         → rcx
;      long long   total_celdas) → rdx
;
;  retorna: cuantas celdas '.' hay en el mapa
;
;  es igualita a contar_caracteres pero hardcodeada con '.'
; =========================================================
global contar_celdas_libres
contar_celdas_libres:
    xor     rax, rax        ; contador = 0
    xor     r9,  r9         ; indice   = 0
    test    rdx, rdx
    jz      .fin_libres

.loop_libres:
    cmp     r9,  rdx        ; ya recorrimos todo?
    jge     .fin_libres

    movzx   r10d, byte [rcx + r9]   ; r10b = mapa[indice]
    cmp     r10b, '.'               ; es camino libre?
    jne     .sig_libre

    inc     rax                     ; si -> contar++

.sig_libre:
    inc     r9
    jmp     .loop_libres

.fin_libres:
    ret                     ; rax = total de celdas libres