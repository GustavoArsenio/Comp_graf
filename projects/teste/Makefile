# Makefile for Labirinto GLUT 3.7 - i686 Windows target

REPO_ROOT := $(abspath ../..)
BUILD_DIR := $(REPO_ROOT)/build/windows-i686
SOURCE := $(REPO_ROOT)/projects/teste/main.cpp
OUTPUT := $(BUILD_DIR)/teste.exe

.PHONY: all clean help

all:
	@echo "Building i686 Windows executable..."
	bash "$(REPO_ROOT)/scripts/build-windows-i686.sh" "$(SOURCE)" "$(OUTPUT)"

clean:
	rm -f "$(OUTPUT)"

help:
	@echo "Comandos: make all, make clean, make help"
	@echo "Para Windows CI: use scripts/build-windows-i686.sh"
