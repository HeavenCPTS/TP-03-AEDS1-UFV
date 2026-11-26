
# ============================================================
# COMPILACAO DO TP3 - AEDS1
# Windows (MinGW/w64devkit) e Linux
#
# COMANDOS:
#   mingw32-make       -> compila
#   mingw32-make run   -> compila e executa
#   mingw32-make clean -> remove arquivos gerados
#
# No Linux, utilize make no lugar de mingw32-make.
# ============================================================

CC = gcc

CFLAGS = -Wall -Wextra -g -std=c99 -I../headers
LDFLAGS = -lm

SRC = ../sources
OUT = output

# Detecta o sistema operacional
ifeq ($(OS),Windows_NT)
    EXEC = $(OUT)/tp3.exe
else
    EXEC = $(OUT)/tp3
endif

# Comandos compativeis com o shell sh
MKDIR = mkdir -p "$(OUT)"
RMDIR = rm -rf "$(OUT)"

# Cabecalhos do projeto
HEADERS = $(wildcard ../headers/*.h)

# Arquivos objeto
OBJS = $(OUT)/main.o \
       $(OUT)/pokemon.o \
       $(OUT)/pokelista.o \
       $(OUT)/centropesquisa.o

# Compilacao
all: $(EXEC)

# Geracao do executavel
$(EXEC): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

# Compilacao do main.c
$(OUT)/main.o: main.c $(HEADERS)
	$(MKDIR)
	$(CC) $(CFLAGS) -c main.c -o $@

# Compilacao dos demais arquivos
$(OUT)/%.o: $(SRC)/%.c $(HEADERS)
	$(MKDIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Compila e executa dentro de TESTE
run: $(EXEC)
	./$(EXEC)

# Remove os arquivos gerados
clean:
	$(RMDIR)

.PHONY: all run clean
