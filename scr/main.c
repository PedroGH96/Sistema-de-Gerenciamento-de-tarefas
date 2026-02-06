#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "menu.h"
#include "task.h"
#include "file_manager.h"

// Definir FILENAME aqui já que não está disponível
#define FILENAME "data/tasks.txt"

// Limpa a tela (cross-platform)
void clear_screen(void) {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// Pausa a execução
void pause_screen(void) {
    printf("\nPressione Enter para continuar...");
    while (getchar() != '\n'); // Limpa buffer
    getchar(); // Aguarda Enter
}

// Exibe cabeçalho
void display_header(void) {
    clear_screen();
    printf("========================================\n");
    printf("      SISTEMA DE GERENCIAMENTO DE TAREFAS\n");
    printf("========================================\n\n");
}

// Cria o menu principal
Menu* menu_create(void) {
    Menu* menu = (Menu*)malloc(sizeof(Menu));
    if (!menu) {
        printf("Erro: Memória insuficiente!\n");
        exit(1);
    }
    
    menu->title = "MENU PRINCIPAL";
    menu->num_options = 6;
    
    // Aloca memória para os ponteiros das opções
    menu->options = (char**)malloc(menu->num_options * sizeof(char*));
    if (!menu->options) {
        free(menu);
        printf("Erro: Memória insuficiente!\n");
        exit(1);
    }
    
    // As strings são literais/estáticas, apenas armazenamos os ponteiros
    menu->options[0] = "1. Adicionar nova tarefa";
    menu->options[1] = "2. Listar todas as tarefas";
    menu->options[2] = "3. Marcar tarefa como concluída";
    menu->options[3] = "4. Remover tarefa";
    menu->options[4] = "5. Salvar e sair";
    menu->options[5] = "6. Sair sem salvar";
    
    return menu;
}

// Libera memória do menu
void menu_destroy(Menu* menu) {
    if (menu) {
        // As strings são literais/estáticas, não alocadas com malloc
        // Portanto, liberamos apenas o array de ponteiros
        if (menu->options) {
            free(menu->options);
        }
        free(menu);
    }
}

// Exibe o menu
void menu_display(const Menu* menu) {
    display_header();
    printf("%s\n", menu->title);
    printf("----------------------------------------\n");
    
    for (int i = 0; i < menu->num_options; i++) {
        printf("  %s\n", menu->options[i]);
    }
    
    printf("----------------------------------------\n");
}

// Obtém escolha do usuário
int menu_get_choice(const Menu* menu) {
    int choice;
    
    while (1) {
        printf("\nDigite sua opção (1-%d): ", menu->num_options);
        
        if (scanf("%d", &choice) != 1) {
            printf("Entrada inválida! Digite um número.\n");
            while (getchar() != '\n'); // Limpa buffer
            continue;
        }
        
        while (getchar() != '\n'); // Limpa buffer do Enter
        
        if (choice < 1 || choice > menu->num_options) {
            printf("Opção inválida! Digite entre 1 e %d.\n", menu->num_options);
        } else {
            break;
        }
    }
    
    return choice;
}

// Função auxiliar para limpar arquivo (usada no caso 5 quando não há tarefas)
void limpar_arquivo_tarefas(void) {
    FILE* file = fopen(FILENAME, "w");
    if (file) {
        fclose(file);
    }
}

// Adiciona uma nova tarefa
void add_new_task(Task** tasks, int* task_count) {
    display_header();
    printf("ADICIONAR NOVA TAREFA\n");
    printf("----------------------------------------\n");
    
    // Encontra o maior ID atual
    int max_id = 0;
    for (int i = 0; i < *task_count; i++) {
        if ((*tasks)[i].id > max_id) {
            max_id = (*tasks)[i].id;
        }
    }
    
    // Realoca memória para mais uma tarefa
    Task* temp;
    if (*task_count == 0) {
        temp = (Task*)malloc(sizeof(Task));
    } else {
        temp = (Task*)realloc(*tasks, (*task_count + 1) * sizeof(Task));
    }
    
    if (!temp) {
        printf("Erro: Não foi possível alocar memória!\n");
        pause_screen();
        return;
    }
    *tasks = temp;
    
    // Obtém dados da nova tarefa
    char name[100];
    char date[20];
    
    printf("Digite o nome da tarefa: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline
    
    printf("Digite a data (DD/MM/AAAA): ");
    fgets(date, sizeof(date), stdin);
    date[strcspn(date, "\n")] = 0; // Remove newline
    
    // Cria a nova tarefa
    int new_id = max_id + 1;
    task_create(&(*tasks)[*task_count], new_id, name, date);
    
    (*task_count)++;
    printf("\n✅ Tarefa adicionada com sucesso! (ID: %d)\n", new_id);
    
    pause_screen();
}

// Lista todas as tarefas
void list_all_tasks(const Task* tasks, int task_count) {
    display_header();
    printf("LISTA DE TAREFAS (%d encontradas)\n", task_count);
    printf("----------------------------------------\n");
    
    if (task_count == 0) {
        printf("Nenhuma tarefa cadastrada.\n");
    } else {
        for (int i = 0; i < task_count; i++) {
            task_print(&tasks[i]);
        }
    }
    
    pause_screen();
}

// Marca tarefa como concluída
void complete_task(Task* tasks, int task_count) {
    display_header();
    printf("MARCAR TAREFA COMO CONCLUÍDA\n");
    printf("----------------------------------------\n");
    
    if (task_count == 0) {
        printf("Nenhuma tarefa cadastrada.\n");
        pause_screen();
        return;
    }
    
    // Lista tarefas pendentes
    printf("Tarefas pendentes:\n");
    int pending_count = 0;
    for (int i = 0; i < task_count; i++) {
        if (!tasks[i].completed) {
            task_print(&tasks[i]);
            pending_count++;
        }
    }
    
    if (pending_count == 0) {
        printf("Todas as tarefas já estão concluídas!\n");
        pause_screen();
        return;
    }
    
    // Pede ID da tarefa
    int task_id;
    printf("\nDigite o ID da tarefa a marcar como concluída: ");
    
    while (1) {
        if (scanf("%d", &task_id) != 1) {
            printf("ID inválido! Digite novamente: ");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n'); // Limpa buffer
        break;
    }
    
    // Procura a tarefa
    int found = 0;
    for (int i = 0; i < task_count; i++) {
        if (tasks[i].id == task_id) {
            if (!tasks[i].completed) {
                task_complete(&tasks[i]);
                printf("\n✅ Tarefa #%d marcada como concluída!\n", task_id);
                found = 1;
            } else {
                printf("\n⚠️  Tarefa #%d já está concluída!\n", task_id);
                found = 1;
            }
            break;
        }
    }
    
    if (!found) {
        printf("\n❌ Tarefa #%d não encontrada!\n", task_id);
    }
    
    pause_screen();
}

// Remove uma tarefa
void remove_task(Task** tasks, int* task_count) {
    display_header();
    printf("REMOVER TAREFA\n");
    printf("----------------------------------------\n");
    
    if (*task_count == 0) {
        printf("Nenhuma tarefa cadastrada.\n");
        pause_screen();
        return;
    }
    
    // Lista todas as tarefas
    for (int i = 0; i < *task_count; i++) {
        task_print(&(*tasks)[i]);
    }
    
    // Pede ID da tarefa
    int task_id;
    printf("\nDigite o ID da tarefa a remover: ");
    
    while (1) {
        if (scanf("%d", &task_id) != 1) {
            printf("ID inválido! Digite novamente: ");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n'); // Limpa buffer
        break;
    }
    
    // Procura a tarefa
    int found_index = -1;
    for (int i = 0; i < *task_count; i++) {
        if ((*tasks)[i].id == task_id) {
            found_index = i;
            break;
        }
    }
    
    if (found_index == -1) {
        printf("\n❌ Tarefa #%d não encontrada!\n", task_id);
        pause_screen();
        return;
    }
    
    // Confirma remoção
    char confirm;
    printf("\nTem certeza que deseja remover a tarefa #%d? (s/n): ", task_id);
    scanf("%c", &confirm);
    while (getchar() != '\n'); // Limpa buffer
    
    if (confirm == 's' || confirm == 'S') {
        // Remove do arquivo (se existir)
        delete_task_from_file(task_id);
        
        // Remove da memória
        if (*task_count == 1) {
            // Única tarefa
            free(*tasks);
            *tasks = NULL;
            *task_count = 0;
        } else {
            // Mover tarefas posteriores
            for (int i = found_index; i < *task_count - 1; i++) {
                (*tasks)[i] = (*tasks)[i + 1];
            }
            
            (*task_count)--;
            
            // Realoca memória
            Task* temp = (Task*)realloc(*tasks, (*task_count) * sizeof(Task));
            if (temp || *task_count == 0) {
                *tasks = temp;
            }
        }
        
        printf("\n✅ Tarefa #%d removida com sucesso!\n", task_id);
    } else {
        printf("\nOperação cancelada.\n");
    }
    
    pause_screen();
}

// Processa a escolha do menu
int menu_handle_choice(int choice, Task** tasks, int* task_count) {
    switch (choice) {
        case 1: // Adicionar tarefa
            add_new_task(tasks, task_count);
            return 1;
            
        case 2: // Listar tarefas
            list_all_tasks(*tasks, *task_count);
            return 1;
            
        case 3: // Marcar como concluída
            complete_task(*tasks, *task_count);
            return 1;
            
        case 4: // Remover tarefa
            remove_task(tasks, task_count);
            return 1;
            
        case 5: // Salvar e sair
            if (*task_count > 0) {
                // Salva todas as tarefas (sobrescreve arquivo)
                save_all_tasks_to_file(*tasks, *task_count);
                printf("\n💾 %d tarefas salvas com sucesso!\n", *task_count);
            } else {
                // Se não há tarefas, limpa o arquivo
                limpar_arquivo_tarefas();
                printf("\n📁 Arquivo de tarefas limpo.\n");
            }
            printf("Saindo...\n");
            return 0;
            
        case 6: // Sair sem salvar
            printf("\n⚠️  Alterações não salvas serão perdidas!\n");
            printf("Tem certeza? (s/n): ");
            char confirm;
            scanf("%c", &confirm);
            while (getchar() != '\n');
            
            if (confirm == 's' || confirm == 'S') {
                printf("Saindo sem salvar...\n");
                return 0;
            }
            printf("Continuando...\n");
            pause_screen();
            return 1;
            
        default:
            printf("Opção inválida!\n");
            pause_screen();
            return 1;
    }
}

// Função principal
int main(void) {
    // Carrega tarefas do arquivo ao iniciar
    Task* tasks = NULL;
    int task_count = 0;
    
    printf("Carregando tarefas do arquivo...\n");
    tasks = load_tasks_from_file(&task_count);
    if (tasks) {
        printf("✅ %d tarefas carregadas com sucesso!\n", task_count);
    } else {
        printf("📁 Nenhum arquivo de tarefas encontrado. Criando nova lista.\n");
    }
    
    pause_screen();
    
    Menu* menu = menu_create();
    int running = 1;
    
    while (running) {
        menu_display(menu);
        int choice = menu_get_choice(menu);
        running = menu_handle_choice(choice, &tasks, &task_count);
    }
    
    // Libera memória
    if (tasks) {
        free(tasks);
    }
    menu_destroy(menu);
    
    printf("\nPrograma encerrado. Até logo!\n");
    return 0;
}