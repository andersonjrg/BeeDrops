#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estruturas.h"

Carga* criarCarga(int idCarga,char *diaSaida){
    Carga *novaC = (Carga*)malloc(sizeof(Carga));
    if(novaC==NULL){
        puts("Erro de alocação de memória.");
        return NULL;
    }
    novaC->idCarga=idCarga;
    strcpy(novaC->diaSaidaCaminhao,diaSaida);
    
    novaC->entregasDaCarga=(FilaEntregas*)malloc(sizeof(FilaEntregas));
    if(novaC->entregasDaCarga==NULL){
        puts("Erro de alocação de memória.");
        free(novaC);
        return NULL;
    }
    inicializarFila(novaC->entregasDaCarga);

    novaC->esq=NULL;
    novaC->dir=NULL;
    return novaC;
}

Carga* inserirCarga(Carga *raiz, Carga *novaC){
    if(raiz==NULL){
        return novaC;
    }
    if(novaC->idCarga<raiz->idCarga){
        raiz->esq=inserirCarga(raiz->esq,novaC);
    }else if(novaC->idCarga>raiz->idCarga){
        raiz->dir=inserirCarga(raiz->dir,novaC);
    }else{
        printf("Carga ID %d já existe!\n",novaC->idCarga);
        free(novaC->entregasDaCarga);
        free(novaC);
    }
    return raiz;
}

Carga* buscarCargaId(Carga *raiz, int idCarga){
    if(raiz==NULL||raiz->idCarga==idCarga){
        return raiz;
    }
    if(idCarga<raiz->idCarga){
        return buscarCargaId(raiz->esq, idCarga);
    }
    return buscarCargaId(raiz->dir, idCarga);
}

void listarCargasEmOrdem(Carga *raiz){
    if(raiz==NULL){
        return;
    }
    listarCargasEmOrdem(raiz->esq);
    printf("Carga ID: %d | Saída Caminhão: %s\n", raiz->idCarga, raiz->diaSaidaCaminhao);
    listarFilaEntregas(raiz->entregasDaCarga);
    listarCargasEmOrdem(raiz->dir);
}