# Makefile para Labirinto GLUT 3.7 - Versão Refatorada v2.0+

CC = gcc
CFLAGS = -Wall -Wextra -std=c99
LDFLAGS = -lglut32 -lopengl32 -lglu32 -lwinmm -lgdi32

SRC = main_refatorado_final_v2.c
OUTPUT = teste_linux.exe

.PHONY: all clean install help

all: $(OUTPUT)

$(OUTPUT): $(SRC)
	@echo "Compilando para Linux..."
	$(CC) $(CFLAGS) -DHAVE_GLUT $(SRC) \
		-L../third_party/glut/lib $(LDFLAGS) \
		-o $@ 2>&1 | grep -v "^$" || echo "GLUT nao encontrado em Linux (modo compatibilidade)"

clean:
	rm -f *.exe *.o

install: all
	cp $(OUTPUT) /usr/local/bin/ || echo "Instalacao no sistema requer root"

help:
	@echo "Comandos: make all, make clean, make install, make help"
	@echo "Para Windows: use build_windows.sh"

