#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tarefas.h"

void menu(void){

    Task tarefas[MAX_TAREFAS];

    int escolha = 0;

    do{
        printf("1-add task\n");
        printf("2-task edit\n");
        printf("3-remove task\n");
        printf("4-task list\n");
        printf("5-exit\n\n");

        printf("Digite o codigo da funcao desejada (Ex:1,2,3,4,5):");
        scanf("%i",&escolha);
        while((getchar())!= '\n');

        printf("\n");

    }while(escolha == 0);

    if(escolha == 1){
        adicionar_tarefa(tarefas);
    }else if(escolha == 2){
        fazer_tarefa(tarefas);
    }else if(escolha == 3){
        remove_tarefa(tarefas);
    }else if(escolha == 4){
        Listar_Tarefas(tarefas);
    }else{
        printf("Programa finalizado !Obrigado por usar!\n");
        return;
    }
}

void adicionar_tarefa(Task *t){

    printf("Digite a tarefa :");
    fgets(t->nome,30,stdin);
    t->nome[strcspn(t->nome,"\r\n")]='\0';

    strcpy(t->concluida ,"nao");

    FILE *arq = fopen("Tarefas.txt","a");

    if(arq == NULL){printf("Erro na abertura do arquivo !");return;}

    fprintf(arq,"Tarefa :%s.|Concluida :%s.\r\n",t->nome,t->concluida);

    fclose(arq);

    printf("Tarefa adicionada com sucesso !\n\n");

    menu();
}

int ler(Task *t){

    int cont = 0;

    FILE *ar = fopen("Tarefas.txt","r");

    if(ar == NULL){printf("Erro na abertura do arquivo !");return -1;}

    while(fscanf(ar, " Tarefa :%29[^.].|Concluida :%3[^.].", t[cont].nome, t[cont].concluida)== 2){
        cont++;
    }

    fclose(ar);

    return cont;
}

void Listar_Tarefas(Task *t){

    int total = ler(t);

    for(int i = 0; i < total; i++){
        printf("Tarefa:%s |Concluida:%s\n",t[i].nome,t[i].concluida);
    }

    printf("\n");

    menu();
}

int busca(Task *t,char name[],int total){

    for(int i = 0;i<total;i++){
        if((strcmp(name,t[i].nome))==0){
            return i;
        }
    }
    printf("Essa tarefa nao pode ser encontrada !\n");
    return -1;
}

void fazer_tarefa(Task *t){

    int total = ler(t);
    char editada[30];

    printf("Digite o nome da tarefa a ser editada :");
    fgets(editada,30,stdin);
    editada[strcspn(editada,"\n")]= '\0';

    int resultado = busca(t,editada,total);

    if(resultado != -1){
        strcpy(t[resultado].concluida,"sim");
    }

    FILE *arq = fopen("Tarefas.txt","w");

    if(arq == NULL){printf("Erro na abertura do arquivo !");return;}

    for(int i =0;i<total;i++){
        fprintf(arq,"Tarefa :%s.|Concluida :%s.\r\n",t[i].nome,t[i].concluida);
    }
    fclose(arq);

    if(resultado != -1){
        printf("\nTarefa editada com sucesso !");
    }

    printf("\n\n");

    menu();
}

void remove_tarefa(Task *t){

    char removida[30];

    printf("Digite a tarefa a ser removida :");
    fgets(removida,30,stdin);
    removida[(strcspn(removida,"\n"))] = '\0';

    int total = ler(t);
    int acho = busca(t,removida,total);

    FILE *arq = fopen("Tarefas.txt","w");

    if(arq == NULL){printf("Erro na abertura do arquivo !");return;}

    for(int i = 0;i<total;i++){
        if(i != acho){
            fprintf(arq,"Tarefa :%s.|Concluida :%s.\r\n",t[i].nome,t[i].concluida);
        }
    }
    fclose(arq);

    if(acho != -1){
        printf("\nTarefa removida com sucesso !\n");
    }

    menu();
}
