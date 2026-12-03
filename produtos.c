#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estruturas.h"

int idProd=1;
Produto* criarProduto(char *nome, double valor){
    Produto *novoP = (Produto*) malloc(sizeof(Produto));
    if(novoP==NULL){
        puts("Erro de alocação de memória");
        return NULL;
    }
    novoP->idProd=idProd;idProd++;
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
        printf("ID: %d\n", temp->idProd);
        printf("NOME: %s\n", temp->nome);
        printf("VALOR: %lf\n\n", temp->valor);
        
        temp=temp->prox;
    }
}

Produto* removerProdutoId(Produto **inicio, int id){
    if(*inicio==NULL){
        puts("Lista vazia");
        return NULL;
    }
    Produto *temp = *inicio;
    while(temp->idProd!=id && temp->prox!=NULL){
        temp=temp->prox;
    }
    if(temp->idProd==id){
        if(temp==*inicio){
            *inicio=temp->prox;
            if(*inicio!=NULL){
                (*inicio)->ant=NULL;
            }
        }else if(temp->prox==NULL){
            temp->ant->prox=NULL;
        }else{
            temp->ant->prox=temp->prox;
            temp->prox->ant=temp->ant;
        }
        temp->ant = NULL;
        temp->prox = NULL;

        puts("Produto removido");
        return temp;
    }else{
        printf("ID %d não encontrado", id);
        return NULL;
    }
}

Produto* buscarProdutoId(Produto *inicio, int id){
    if(inicio==NULL){
        puts("Lista vazia\n");
        return NULL;
    }
    Produto *temp =inicio;
    while(temp!=NULL){
        if(temp->idProd==id){
            return temp;
        }
        temp=temp->prox;
    }
        puts("ID do produto não encontrado");
        return NULL;
}
