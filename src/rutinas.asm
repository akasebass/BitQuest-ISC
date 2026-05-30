; rutinas.asm bitquest
; fase 3 implementacion de validar_movimiento y detectar_objeto
; convencion de llamada windows x64

; argumentos:
; 1 rcx, 2 rdx, 3 r8, 4 r9
; el 5to arg [rsp+40] q va en la pila porque ya no cabia en registros

section .text

; prubea de nasm 
global nasm_test
nasm_test:
   mov rax, 42
    ret

; func 2 validar_movimiento
; ve si el jugador se peude mover a la nueva cordenada o choca
; regresa 1 si se mueve, 0 si es una pared q es un #
global validar_movimiento
validar_movimiento:
  ; calulcar el indice linel del mapa
   mov rax, r8      ; rax = nva fila
    imul rax, rdx    ; mulitplicar por las columnas
   add rax, r9      ; sumarle la clumna

   ; leer lo q hay en la celda
    movzx r10d, byte [rcx + rax]  ; sacar el char del mapa

   ; chcar si es una pared en ascii 
   cmp r10b, '#'
    je .bloqueado

   mov rax, 1  ; si se puede we
   ret

.bloqueado:
   xor rax, rax ; pared = 0
    ret


; func 4 detectar_objeto
; checa si en la fila y col dadas esta el onjetivo 
global detectar_objeto
detectar_objeto:
   ; scar el inidice igual que ariba
   mov rax, r8     
    imul rax, rdx   
   add rax, r9     

   ; leer caracter del mapa
    movzx r10d, byte [rcx + rax]

   ; sacar el 5to parametro dsd el stack (el objetivo)
   movzx r11d, byte [rsp + 40] 

   ; compramos celda con el obajetivo
   cmp r10b, r11b
    je .lo_encontro

   xor rax, rax ; no coinciden
   ret

.lo_encontro:
    mov rax, 1  ; si es igual
    ret


; func 1 contar_cracteres q falta hacer (fase 4)
global contar_caracteres
contar_caracteres:
   xor rax, rax
    ret

; calcular_puntaje q no esta echa todavia
global calcular_puntaje
calcular_puntaje:
   xor rax, rax
    ret

; func 5 celdas libres
global contar_celdas_libres
contar_celdas_libres:
   xor rax, rax
    ret