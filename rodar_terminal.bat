@echo off
chcp 65001 >nul
cd /d "%~dp0"
echo === Sistema de Biblioteca (versao terminal, so C) ===

where gcc >nul 2>nul
if errorlevel 1 (
    echo [ERRO] gcc nao encontrado. Instale o MinGW-w64 / MSYS2 e adicione ao PATH.
    pause & exit /b 1
)

gcc main.c biblioteca.c lista.c fila.c -o biblioteca.exe
if errorlevel 1 ( echo [ERRO] Falha na compilacao. & pause & exit /b 1 )

biblioteca.exe
pause
