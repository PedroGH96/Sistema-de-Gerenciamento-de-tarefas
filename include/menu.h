#ifndef MENU_H
#define MENU_H

#include "task.h"

// Estrutura do menu
typedef struct {
    char* title;
    char** options;
    int num_options;
} Menu;

// Cria e inicializa um menu
Menu* menu_create(void);

// Libera a memória do menu
void menu_destroy(Menu* menu);

// Exibe o menu na tela
void menu_display(const Menu* menu);

// Obtém a escolha do usuário
int menu_get_choice(const Menu* menu);

// Processa a escolha do usuário (SEM parâmetro menu não usado)
int menu_handle_choice(int choice, Task** tasks, int* task_count);

// Funções auxiliares do menu
void display_header(void);
void clear_screen(void);
void pause_screen(void);

#endif // MENU_H