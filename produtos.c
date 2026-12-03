#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Produto{
    int id;
    char nome[50];
    double valor;
    struct Produto *ant,*prox;
}Produto;

int id=1;
Produto* criarProduto(char *nome, double valor){
    Produto *novoP = (Produto*) malloc(sizeof(Produto));
    if(novoP==NULL){
        puts("Erro de alocação de memória");
        return NULL;
    }
    novoP->id=id;id++;
    strcpy(novoP->nome,nome);
    novoP->valor=valor;
    novoP->ant=NULL;
    novoP->prox=NULL;
    return novoP;
}


//no fim
void inserirProduto(Produto **inicio,Produto *novoP){
    if(*inicio==NULL){
        *inicio=novoP;
        return;
    }
    Produto *temp= *inicio;
    while(temp->prox!=NULL){
        temp=temp->prox;
    }
    temp->prox=novoP;
    novoP->ant=temp;

} 


void listarProdutos(Produto *inicio){
    Produto *temp= inicio;

    puts("Lista Produtos");
    while(temp!=NULL){
        printf("ID: %d\n", temp->id);
        printf("NOME: %s\n", temp->nome);
        printf("VALOR: %lf\n\n", temp->valor);
        
        temp=temp->prox;
    }
}


void removerProdutoId(Produto **inicio, int id){
    if(*inicio==NULL){
        puts("Lista vazia");
        return;
    }
    Produto *temp = *inicio;
    while(temp->id!=id && temp->prox!=NULL){
        temp=temp->prox;
    }
    if(temp->id==id){
        if(temp==*inicio){
            *inicio=temp->prox;
            if(*inicio!=NULL){
                (*inicio)->ant=NULL;
            }
            free(temp);
        }else if(temp->prox==NULL){
            temp->ant->prox=NULL;
            free(temp);
        }else{
            temp->ant->prox=temp->prox;
            temp->prox->ant=temp->ant;
            free(temp);
        }
        puts("Produto removido");
        return;
    }else{
        printf("ID %d não encontrado", id);
    }
}

void buscarProdutoId(Produto *inicio, int id){
    if(inicio==NULL){
        puts("Lista vazia\n");
        return;
    }
    Produto *temp =inicio;
    while(temp!=NULL){
        if(temp->id==id){
            printf("ID: %d\n", temp->id);
            printf("NOME: %s\n", temp->nome);
            printf("VALOR: %lf\n\n", temp->valor);
            return;
        }
        temp=temp->prox;
    }
        puts("ID não encontrado");
}
