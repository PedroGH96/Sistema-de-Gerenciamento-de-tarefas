#ifndef TASK_H
#define TASK_H

typedef struct {
    int id;
    char name[100];
    char date[20];
    int completed;
} Task;

// Princípio da Responsabilidade Única:
// Esta interface só declara operações sobre Task
void task_create(Task* task, int id, const char* name, const char* date);
void task_print(const Task* task);
void task_complete(Task* task);

#endif