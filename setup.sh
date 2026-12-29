#!/bin/bash

# 🚀 Cross-Platform Setup Script for Social Media Downloader
# Works on: Linux, macOS, Cygwin

echo ""
echo "  ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓"
echo "  ┃  🎥 Social Media Downloader - Setup      ┃"
echo "  ┃     Linux / macOS / WSL                  ┃"
echo "  ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛"
echo ""

# Detect OS
OS_TYPE=$(uname -s)
echo "  🔍 Rilevato: $OS_TYPE"
echo ""

# Check Python
echo "  ⏳ Verifica Python3..."
if ! command -v python3 &> /dev/null; then
    echo "  ❌ Python3 non trovato. Installazione..."
    if [[ "$OS_TYPE" == "Darwin" ]]; then
        brew install python3
    elif [[ "$OS_TYPE" == "Linux" ]]; then
        if command -v apt-get &> /dev/null; then
            sudo apt-get update && sudo apt-get install -y python3 python3-pip
        elif command -v dnf &> /dev/null; then
            sudo dnf install -y python3 python3-pip
        elif command -v pacman &> /dev/null; then
            sudo pacman -S python
        fi
    fi
else
    echo "  ✅ Python3 trovato: $(python3 --version)"
fi
echo ""

# Install yt-dlp
echo "  ⏳ Installazione di yt-dlp..."
pip3 install -U yt-dlp
if [ $? -eq 0 ]; then
    echo "  ✅ yt-dlp installato"
else
    echo "  ⚠️  Errore nell'installazione di yt-dlp"
fi
echo ""

# Install ffmpeg
echo "  ⏳ Verifica di ffmpeg..."
if ! command -v ffmpeg &> /dev/null; then
    echo "  ❌ ffmpeg non trovato. Installazione..."
    
    if [[ "$OS_TYPE" == "Darwin" ]]; then
        # macOS
        if command -v brew &> /dev/null; then
            brew install ffmpeg
            echo "  ✅ ffmpeg installato via Homebrew"
        else
            echo "  ⚠️  Installa Homebrew da https://brew.sh/"
            exit 1
        fi
    elif [[ "$OS_TYPE" == "Linux" ]]; then
        # Linux
        if command -v apt-get &> /dev/null; then
            sudo apt-get update && sudo apt-get install -y ffmpeg
        elif command -v dnf &> /dev/null; then
            sudo dnf install -y ffmpeg
        elif command -v pacman &> /dev/null; then
            sudo pacman -S ffmpeg
        fi
        echo "  ✅ ffmpeg installato"
    fi
else
    echo "  ✅ ffmpeg già installato: $(ffmpeg -version | head -n 1)"
fi
echo ""

# Check GCC
echo "  ⏳ Verifica GCC..."
if ! command -v gcc &> /dev/null; then
    echo "  ❌ GCC non trovato. Installazione..."
    if [[ "$OS_TYPE" == "Darwin" ]]; then
        xcode-select --install
    elif [[ "$OS_TYPE" == "Linux" ]]; then
        if command -v apt-get &> /dev/null; then
            sudo apt-get install -y build-essential
        elif command -v dnf &> /dev/null; then
            sudo dnf install -y gcc
        fi
    fi
else
    echo "  ✅ GCC trovato: $(gcc --version | head -n 1)"
fi
echo ""

# Compile
echo "  ⏳ Compilazione del programma..."
make clean 2>/dev/null
make
if [ $? -eq 0 ]; then
    echo "  ✅ Compilazione completata!"
else
    echo "  ⚠️  Errore di compilazione"
    exit 1
fi
echo ""

echo "  ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓"
echo "  ┃      ✨ Setup completato! 🎉            ┃"
echo "  ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛"
echo ""
echo "  🚀 Avvia con: ./social_downloader"
echo "  📁 I download verranno salvati in: ./downloads/"
echo ""

