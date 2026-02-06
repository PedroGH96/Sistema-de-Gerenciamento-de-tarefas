#include <stdio.h>
#include <string.h>
#include "task.h"

void task_create(Task* task, int id, const char* name, const char* date) {
    task->id = id;
    strncpy(task->name, name, sizeof(task->name) - 1);
    strncpy(task->date, date, sizeof(task->date) - 1);
    task->completed = 0;
}

void task_print(const Task* task) {
    printf("[%c] #%d - %s (Criada em: %s)\n",
           task->completed ? 'X' : ' ',
           task->id,
           task->name,
           task->date);
}

void task_complete(Task* task) {
    task->completed = 1;
}