#!/bin/bash

# 🚀 Cross-Platform Setup Script for Social Media Downloader
# Works on: Linux, macOS, WSL

echo ""
echo "  ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓"
echo "  ┃  🎥 Social Media Downloader - Setup      ┃"
echo "  ┃     Linux / macOS / WSL                  ┃"
echo "  ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛"
echo ""

# Detect OS
OS_TYPE=$(uname -s)
echo "  🔍 Detected: $OS_TYPE"
echo ""

# Check Python
echo "  ⏳ Checking Python3..."
if ! command -v python3 &> /dev/null; then
    echo "  ❌ Python3 not found. Installing..."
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
    echo "  ✅ Python3 found: $(python3 --version)"
fi
echo ""

# Install yt-dlp
echo "  ⏳ Installing yt-dlp..."
pip3 install -U yt-dlp
if [ $? -eq 0 ]; then
    echo "  ✅ yt-dlp installed"
else
    echo "  ⚠️  Error installing yt-dlp"
fi
echo ""

# Install ffmpeg
echo "  ⏳ Checking ffmpeg..."
if ! command -v ffmpeg &> /dev/null; then
    echo "  ❌ ffmpeg not found. Installing..."
    
    if [[ "$OS_TYPE" == "Darwin" ]]; then
        if command -v brew &> /dev/null; then
            brew install ffmpeg
            echo "  ✅ ffmpeg installed via Homebrew"
        else
            echo "  ⚠️  Please install Homebrew from https://brew.sh/"
            exit 1
        fi
    elif [[ "$OS_TYPE" == "Linux" ]]; then
        if command -v apt-get &> /dev/null; then
            sudo apt-get update && sudo apt-get install -y ffmpeg
        elif command -v dnf &> /dev/null; then
            sudo dnf install -y ffmpeg
        elif command -v pacman &> /dev/null; then
            sudo pacman -S ffmpeg
        fi
        echo "  ✅ ffmpeg installed"
    fi
else
    echo "  ✅ ffmpeg already installed: $(ffmpeg -version | head -n 1)"
fi
echo ""

# Check GCC
echo "  ⏳ Checking GCC..."
if ! command -v gcc &> /dev/null; then
    echo "  ❌ GCC not found. Installing..."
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
    echo "  ✅ GCC found: $(gcc --version | head -n 1)"
fi
echo ""

# Compile
echo "  ⏳ Compiling program..."
make clean 2>/dev/null
make
if [ $? -eq 0 ]; then
    echo "  ✅ Compilation complete!"
else
    echo "  ⚠️  Compilation error"
    exit 1
fi
echo ""

echo "  ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓"
echo "  ┃      ✨ Setup complete! 🎉               ┃"
echo "  ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛"
echo ""
echo "  🚀 Run with: ./social_downloader"
echo "  📁 Downloads will be saved in: ./downloads/"
echo ""
