#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include "task.h"

// Salva uma tarefa no arquivo
void save_task_to_file(const Task* task);

// Carrega tarefas do arquivo
Task* load_tasks_from_file(int* count);

// Remove tarefa do arquivo
void delete_task_from_file(int task_id);

// Salva todas as tarefas (sobrescreve arquivo)
void save_all_tasks_to_file(Task* tasks, int count);

#endif