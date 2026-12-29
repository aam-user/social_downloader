CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
TARGET = social_downloader
SRC = src/social_downloader.c
OBJ = $(SRC:.c=.o)

# Platform detection
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Linux)
    TARGET := social_downloader
endif
ifeq ($(UNAME_S),Darwin)
    TARGET := social_downloader
endif
ifeq ($(OS),Windows_NT)
    TARGET := social_downloader.exe
endif

.PHONY: all clean setup help

all: $(TARGET)

$(TARGET): $(OBJ)
	@echo "🔗 Linking..."
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)
	@echo "✅ Build completato: $(TARGET)"

$(OBJ): $(SRC)
	@echo "📝 Compiling..."
	$(CC) $(CFLAGS) -c $(SRC) -o $(OBJ)

clean:
	@echo "🧹 Pulizia..."
	rm -f $(OBJ) $(TARGET) social_downloader.exe
	@echo "✅ Pulizia completata"

setup:
	@echo "🚀 Setup automatico..."
ifeq ($(OS),Windows_NT)
	setup.bat
else
	./setup.sh
endif

help:
	@echo "╔══════════════════════════════════════════╗"
	@echo "║  Social Media Downloader v2.1 - Makefile ║"
	@echo "╚══════════════════════════════════════════╝"
	@echo ""
	@echo "Targets disponibili:"
	@echo "  make               - Compila il programma"
	@echo "  make clean         - Rimuove file compilati"
	@echo "  make setup         - Installa dipendenze"
	@echo "  make help          - Mostra questo aiuto"
	@echo ""
	@echo "Uso rapido:"
	@echo "  make                 # Build"
	@echo "  ./social_downloader  # Esegui (Linux/macOS)"
	@echo "  social_downloader.exe # Esegui (Windows)"
	@echo ""

