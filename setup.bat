@echo off
REM 🎥 Social Media Downloader v2.1 - Setup Script for Windows
REM Auto-installs all dependencies: yt-dlp, ffmpeg, Python3

setlocal enabledelayedexpansion
cls

echo.
echo   ╔══════════════════════════════════════════╗
echo   ║  🎥 Social Media Downloader - Windows    ║
echo   ╚══════════════════════════════════════════╝
echo.

REM Check Python
echo   ⏳ Verifica Python3...
python --version >nul 2>&1
if errorlevel 1 (
    echo   ❌ Python non trovato!
    echo.
    echo   Opzioni di installazione:
    echo   1. Scarica da: https://www.python.org/
    echo   2. Usa Windows Package Manager: winget install python
    echo   3. Usa Chocolatey: choco install python
    echo.
    pause
    exit /b 1
)
for /f "tokens=*" %%i in ('python --version 2^>^&1') do set PYTHON_VER=%%i
echo   ✅ %PYTHON_VER% trovato
echo.

REM Install yt-dlp
echo   ⏳ Installazione di yt-dlp...
pip install -U yt-dlp >nul 2>&1
if errorlevel 1 (
    echo   ❌ Errore nell'installazione di yt-dlp
    pause
    exit /b 1
)
echo   ✅ yt-dlp installato
echo.

REM Check ffmpeg
echo   ⏳ Verifica ffmpeg...
ffmpeg -version >nul 2>&1
if errorlevel 1 (
    echo   ❌ ffmpeg non trovato. Installazione...
    echo.
    echo   Opzioni di installazione:
    echo   1. Chocolatey: choco install ffmpeg
    echo   2. Windows Package Manager: winget install ffmpeg
    echo   3. Scarica da: https://ffmpeg.org/download.html
    echo.
    echo   ⏳ Provo ad installare via pip (ffmpeg-python)...
    pip install ffmpeg-python >nul 2>&1
) else (
    for /f "tokens=*" %%i in ('ffmpeg -version 2^>^&1 ^| findstr /r "ffmpeg version"') do set FFMPEG_VER=%%i
    echo   ✅ ffmpeg trovato: !FFMPEG_VER!
)
echo.

REM Check/Install GCC
echo   ⏳ Verifica GCC...
gcc --version >nul 2>&1
if errorlevel 1 (
    echo   ❌ GCC non trovato!
    echo.
    echo   Installazione opzioni:
    echo   1. Chocolatey: choco install gcc
    echo   2. MinGW: Scarica da https://www.mingw-w64.org/
    echo   3. Windows Package Manager: winget install mingw
    echo.
    pause
    exit /b 1
) else (
    for /f "tokens=*" %%i in ('gcc --version 2^>^&1 ^| findstr /r "gcc"') do set GCC_VER=%%i
    echo   ✅ GCC trovato: !GCC_VER!
)
echo.

REM Compile
echo   ⏳ Compilazione del programma...
if exist social_downloader.exe (
    del social_downloader.exe
)
gcc -Wall -Wextra -std=c99 -O2 -o social_downloader.exe src\social_downloader.c >nul 2>&1
if errorlevel 1 (
    echo   ❌ Errore di compilazione
    pause
    exit /b 1
) else (
    echo   ✅ Compilazione completata!
)
echo.

echo   ╔════════════════════════════════════════╗
echo   ║       ✨ Setup completato! 🎉         ║
echo   ╚════════════════════════════════════════╝
echo.
echo   🚀 Avvia con: social_downloader.exe
echo   📁 I download saranno salvati in: downloads\
echo.
pause

