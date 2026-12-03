#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct Entrega{
    int idProd;
    char cpfDest[12];
    char nomeDest[50];
    struct Entrega *prox; 
}Entrega;

typedef struct FilaEntregas{
    struct Entregas *frente,*tras;
}FilaEntregas;

void inicializarFila(FilaEntregas *fila){
    fila->frente=NULL;
    fila->tras=NULL;
}

Entrega* criarEntrega(FilaEntregas *fila,char *cpfDest, char *nomeDest, Produto *produto){
    Entrega *novaE = (Entrega*) malloc(sizeof(Entrega));
    if(novaE==NULL){
        puts("Erro de alocação de memória");
        return NULL;
    }
    novaE->idProd=produto->id;
    strcpy(novaE->nomeDest,nomeDest);
    strcpy(novaE->cpfDest,cpfDest);
    novaE->prox=NULL;
    return novaE;
}

void inserirNaFila(FilaEntregas *fila, Entrega *entrega){
    fila->tras->prox=entrega;
    fila->tras=entrega;
    

}