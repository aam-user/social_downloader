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
echo   ⏳ Checking Python3...
python --version >nul 2>&1
if errorlevel 1 (
    echo   ❌ Python not found!
    echo.
    echo   Installation options:
    echo   1. Download from: https://www.python.org/
    echo   2. Use Windows Package Manager: winget install Python.Python.3.12
    echo   3. Use Chocolatey: choco install python
    echo.
    pause
    exit /b 1
)
for /f "tokens=*" %%i in ('python --version 2^>^&1') do set PYTHON_VER=%%i
echo   ✅ %PYTHON_VER% found
echo.

REM Install yt-dlp
echo   ⏳ Installing yt-dlp...
pip install -U yt-dlp >nul 2>&1
if errorlevel 1 (
    echo   ❌ Error installing yt-dlp
    pause
    exit /b 1
)
echo   ✅ yt-dlp installed
echo.

REM Check ffmpeg
echo   ⏳ Checking ffmpeg...
ffmpeg -version >nul 2>&1
if errorlevel 1 (
    echo   ❌ ffmpeg not found!
    echo.
    echo   Installation options:
    echo   1. Windows Package Manager: winget install Gyan.FFmpeg
    echo   2. Chocolatey: choco install ffmpeg
    echo   3. Download from: https://ffmpeg.org/download.html
    echo.
) else (
    for /f "tokens=*" %%i in ('ffmpeg -version 2^>^&1 ^| findstr /r "ffmpeg version"') do set FFMPEG_VER=%%i
    echo   ✅ ffmpeg found: !FFMPEG_VER!
)
echo.

REM Check/Install GCC
echo   ⏳ Checking GCC...
gcc --version >nul 2>&1
if errorlevel 1 (
    echo   ❌ GCC not found!
    echo.
    echo   Installation options:
    echo   1. Windows Package Manager: winget install BrechtSanders.WinLibs.POSIX.UCRT
    echo   2. Chocolatey: choco install mingw
    echo   3. MinGW-w64: https://www.mingw-w64.org/
    echo.
    pause
    exit /b 1
) else (
    for /f "tokens=*" %%i in ('gcc --version 2^>^&1 ^| findstr /r "gcc"') do set GCC_VER=%%i
    echo   ✅ GCC found: !GCC_VER!
)
echo.

REM Compile
echo   ⏳ Compiling program...
if exist social_downloader.exe (
    del social_downloader.exe
)
gcc -Wall -Wextra -std=c99 -O2 -o social_downloader.exe src\social_downloader.c >nul 2>&1
if errorlevel 1 (
    echo   ❌ Compilation error
    pause
    exit /b 1
) else (
    echo   ✅ Compilation complete!
)
echo.

echo   ╔══════════════════════════════════════════╗
echo   ║       ✨ Setup complete! 🎉              ║
echo   ╚══════════════════════════════════════════╝
echo.
echo   🚀 Run with: social_downloader.exe
echo   📁 Downloads will be saved in: downloads\
echo.
pause
