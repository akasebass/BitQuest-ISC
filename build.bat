@echo off
REM =========================================================
REM  build.bat — Script de compilacion para BitQuest
REM  Requiere: NASM y MinGW-w64 (GCC) en el PATH de Windows
REM  Uso: Doble clic o ejecutar desde CMD en la carpeta raiz
REM =========================================================

echo.
echo  ============================================
echo   BitQuest — Sistema de Compilacion
echo  ============================================
echo.

REM --- Crear carpeta de objetos si no existe ---
if not exist obj mkdir obj

REM --- Paso 1: Ensamblar NASM (formato win64) ---
echo  [1/3] Ensamblando rutinas.asm con NASM...
nasm -f win64 src\rutinas.asm -o obj\rutinas.obj
if %errorlevel% neq 0 (
    echo  [ERROR] Fallo en NASM. Verifica que nasm.exe este en el PATH.
    pause
    exit /b 1
)
echo  [OK] rutinas.obj generado.

REM --- Paso 2: Compilar archivos C ---
echo  [2/3] Compilando archivos C con GCC...
gcc -c src\main.c  -Iinclude -Wall -Wextra -o obj\main.o
if %errorlevel% neq 0 ( echo  [ERROR] Fallo compilando main.c  & pause & exit /b 1 )

gcc -c src\juego.c -Iinclude -Wall -Wextra -o obj\juego.o
if %errorlevel% neq 0 ( echo  [ERROR] Fallo compilando juego.c & pause & exit /b 1 )

echo  [OK] Objetos C generados.

REM --- Paso 3: Enlazar todo ---
echo  [3/3] Enlazando para generar BitQuest.exe...
gcc obj\main.o obj\juego.o obj\rutinas.obj -o BitQuest.exe
if %errorlevel% neq 0 (
    echo  [ERROR] Fallo en el enlace. Revisa los prototipos extern en juego.h.
    pause
    exit /b 1
)

echo.
echo  [EXITO] BitQuest.exe generado correctamente.
echo  [RUN]   Ejecuta:  BitQuest.exe
echo.
pause