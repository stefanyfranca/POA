@echo off
if not exist bin mkdir bin
gcc -Wall -Wextra -pedantic -std=c99 -Iinclude src\main.c src\diff.c src\pipeline.c src\menu.c -o bin\vcs_engine.exe
if %ERRORLEVEL% EQU 0 (
    echo [OK] Compilacao concluida: bin\vcs_engine.exe
) else (
    echo [ERRO] Falha na compilacao.
)
