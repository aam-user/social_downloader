CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
TARGET = youtube_downloader
SRC = youtube_downloader.c
OBJ = $(SRC:.c=.o)

# Platform detection
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Linux)
    TARGET := youtube_downloader
endif
ifeq ($(UNAME_S),Darwin)
    TARGET := youtube_downloader
endif
ifeq ($(OS),Windows_NT)
    TARGET := youtube_downloader.exe
endif

.PHONY: all clean setup help

all: $(TARGET)

$(TARGET): $(OBJ)
	@echo "🔗 Linking..."
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)
	@echo "✅ Build completato: $(TARGET)"

$(OBJ): $(SRC)
	@echo "📝 Compiling..."
	$(CC) $(CFLAGS) -c $(SRC)

clean:
	@echo "🧹 Pulizia..."
	rm -f $(OBJ) $(TARGET) youtube_downloader.exe
	@echo "✅ Pulizia completata"

setup:
	@echo "🚀 Setup automatico..."
ifeq ($(OS),Windows_NT)
	setup.bat
else
	./setup.sh
endif

help:
	@echo "╔════════════════════════════════════════╗"
	@echo "║   YouTube Downloader v2.0 - Makefile   ║"
	@echo "╚════════════════════════════════════════╝"
	@echo ""
	@echo "Targets disponibili:"
	@echo "  make               - Compila il programma"
	@echo "  make clean         - Rimuove file compilati"
	@echo "  make setup         - Installa dipendenze"
	@echo "  make help          - Mostra questo aiuto"
	@echo ""
	@echo "Uso rapido:"
	@echo "  make               # Build"
	@echo "  ./youtube_downloader # Esegui (Linux/macOS)"
	@echo "  youtube_downloader.exe # Esegui (Windows)"
	@echo ""

