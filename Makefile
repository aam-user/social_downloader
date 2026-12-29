CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
TARGET = social_downloader
SRC = src/social_downloader.c src/tui.c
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
	@echo "✅ Build complete: $(TARGET)"

src/%.o: src/%.c src/tui.h
	@echo "📝 Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@echo "🧹 Cleaning..."
	rm -f $(OBJ) $(TARGET) social_downloader.exe
	@echo "✅ Clean complete"

setup:
	@echo "🚀 Running automated setup..."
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
	@echo "Available targets:"
	@echo "  make               - Compile the program"
	@echo "  make clean         - Remove compiled files"
	@echo "  make setup         - Install dependencies"
	@echo "  make help          - Show this help"
	@echo ""
	@echo "Quick usage:"
	@echo "  make                 # Build"
	@echo "  ./social_downloader  # Run (Linux/macOS)"
	@echo "  social_downloader.exe # Run (Windows)"
	@echo ""

