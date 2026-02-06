#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file_manager.h"

#define FILENAME "data/tasks.txt"

void save_task_to_file(const Task* task) {
    FILE* file = fopen(FILENAME, "a");
    if (!file) {
        system("mkdir data 2> nul || mkdir data 2> /dev/null");
        file = fopen(FILENAME, "a");
        if (!file) {
            printf("Erro ao criar/abrir arquivo!\n");
            return;
        }
    }
    
    fprintf(file, "%d|%s|%s|%d\n", 
            task->id, 
            task->name, 
            task->date, 
            task->completed);
    
    fclose(file);
}

Task* load_tasks_from_file(int* count) {
    FILE* file = fopen(FILENAME, "r");
    if (!file) {
        *count = 0;
        return NULL;
    }
    
    Task* tasks = NULL;
    *count = 0;
    
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\n")] = 0;
        
        Task task;
        char* token = strtok(line, "|");
        if (!token) continue;
        task.id = atoi(token);
        
        token = strtok(NULL, "|");
        if (!token) continue;
        strncpy(task.name, token, sizeof(task.name) - 1);
        task.name[sizeof(task.name) - 1] = '\0';
        
        token = strtok(NULL, "|");
        if (!token) continue;
        strncpy(task.date, token, sizeof(task.date) - 1);
        task.date[sizeof(task.date) - 1] = '\0';
        
        token = strtok(NULL, "|");
        if (!token) continue;
        task.completed = atoi(token);
        
        tasks = (Task*)realloc(tasks, (*count + 1) * sizeof(Task));
        tasks[*count] = task;
        (*count)++;
    }
    
    fclose(file);
    return tasks;
}

void delete_task_from_file(int task_id) {
    // Carrega todas as tarefas
    int count;
    Task* tasks = load_tasks_from_file(&count);
    
    if (count == 0) {
        free(tasks);
        return;
    }
    
    // Abre arquivo para sobrescrever
    FILE* file = fopen(FILENAME, "w");
    if (!file) {
        free(tasks);
        return;
    }
    
    // Reescreve todas exceto a removida
    for (int i = 0; i < count; i++) {
        if (tasks[i].id != task_id) {
            fprintf(file, "%d|%s|%s|%d\n", 
                    tasks[i].id, 
                    tasks[i].name, 
                    tasks[i].date, 
                    tasks[i].completed);
        }
    }
    
    fclose(file);
    free(tasks);
}

void save_all_tasks_to_file(Task* tasks, int count) {
    // Abre arquivo para sobrescrever
    FILE* file = fopen(FILENAME, "w");
    if (!file) {
        system("mkdir data 2> nul || mkdir data 2> /dev/null");
        file = fopen(FILENAME, "w");
        if (!file) {
            printf("Erro ao criar/abrir arquivo!\n");
            return;
        }
    }
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "%d|%s|%s|%d\n", 
                tasks[i].id, 
                tasks[i].name, 
                tasks[i].date, 
                tasks[i].completed);
    }
    
    fclose(file);
}