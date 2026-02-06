CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -pedantic
TARGET = gerenciador_tarefas
SRC_DIR = src
DATA_DIR = data

SRC = $(SRC_DIR)/main.c $(SRC_DIR)/task.c $(SRC_DIR)/file_manager.c $(SRC_DIR)/menu.c
OBJ = $(SRC:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^
	@echo "\n✅ Compilação concluída! Execute: ./$(TARGET)"

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)
	@echo "Arquivos de compilação removidos."

setup:
	mkdir -p $(DATA_DIR)
	@echo "Estrutura de pastas criada."

help:
	@echo "Comandos disponíveis:"
	@echo "  make all     - Compila o projeto"
	@echo "  make run     - Compila e executa"
	@echo "  make clean   - Remove arquivos compilados"
	@echo "  make setup   - Cria estrutura de pastas"
	@echo "  make help    - Mostra esta ajuda"

.PHONY: all run clean setup help