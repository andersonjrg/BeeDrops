#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estruturas.h"

void inicializarFila(FilaEntregas *fila){
    fila->frente=NULL;
    fila->tras=NULL;
}

int filaVazia(FilaEntregas *fila){
    if(fila->frente==NULL && fila->tras==NULL){
        return 1;
    }
    return 0;
}

Entrega* criarEntrega(char *cpfDest, char *nomeDest, Produto *produto){
    Entrega *novaE = (Entrega*) malloc(sizeof(Entrega));
    if(novaE==NULL){
        puts("Erro de alocação de memória");
        return NULL;
    }
    novaE->idProd=produto->idProd;
    strcpy(novaE->nomeDest,nomeDest);
    strcpy(novaE->cpfDest,cpfDest);
    novaE->prox=NULL;
    return novaE;
}

void enfileirarEntrega(FilaEntregas *fila, Entrega *entrega){
    if(filaVazia(fila)){
        fila->frente=entrega;
        fila->tras=entrega;
    } else {
        fila->tras->prox=entrega;
        fila->tras=entrega;
    }
}

Entrega* desinfileirarEntrega(FilaEntregas *fila){
    if(filaVazia(fila)){
        printf("Fila de entregas vazia\n");
        return NULL;
    }
    Entrega *removida = fila->frente;
    fila->frente=removida->prox;
    
    if(fila->frente==NULL){
        fila->tras==NULL;
    }
    removida->prox =NULL;
    return removida;
}

void listarFilaEntregas(FilaEntregas *fila){
    if(filaVazia(fila)){
        puts("Nenhuma entrega na fila.");
        return;
    }
    Entrega *temp=fila->frente;
    while(temp!=NULL){
        printf("Produto ID: %d | Destinatário: %s | CPF: %s\n",
        temp->idProd, temp->nomeDest, temp->cpfDest);
        temp=temp->prox;
    }
    puts("");
}
 