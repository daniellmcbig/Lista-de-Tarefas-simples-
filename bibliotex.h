#ifndef TAREFAS_H
#define TAREFAS_H

#define MAX_TAREFAS 20

typedef struct Tarefa {
    char nome[30];
    char concluida[4];
} Task;

void menu(void);
void adicionar_tarefa(Task *t);
int  ler(Task *t);
void Listar_Tarefas(Task *t);
int  busca(Task *t, char name[], int total);
void fazer_tarefa(Task *t);
void remove_tarefa(Task *t);

#endif
