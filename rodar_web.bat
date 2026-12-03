@echo off
chcp 65001 >nul
cd /d "%~dp0"
echo === Sistema de Biblioteca (versao web) ===

where gcc >nul 2>nul
if errorlevel 1 (
    echo [ERRO] gcc nao encontrado. Instale o MinGW-w64 / MSYS2 e adicione ao PATH.
    pause & exit /b 1
)
where python >nul 2>nul
if errorlevel 1 (
    echo [ERRO] Python nao encontrado. Instale em python.org marcando "Add to PATH".
    pause & exit /b 1
)

echo Compilando libbiblioteca.dll ...
gcc -shared -o libbiblioteca.dll biblioteca.c lista.c fila.c
if errorlevel 1 ( echo [ERRO] Falha na compilacao. & pause & exit /b 1 )

echo Instalando dependencias (requirements.txt) ...
python -m pip install -q -r requirements.txt

echo.
echo Abrindo http://localhost:5000  (feche esta janela para parar o servidor)
start "" http://localhost:5000
python app.py
pause
