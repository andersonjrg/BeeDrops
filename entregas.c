#include <stdio.h>
#include <stdlib.h>
#include <string.h>


idProd=1;
typedef struct Entrega{
    int idProd;
    char cpfDest[12];
    char nomeDest[50];
    struct Entrega *ant,*prox; 
}Entrega;

typedef struct FilaEntregas{
    struct Entregas *ant,*prox;
}FilaEntregas;


Entrega* criarEntrega(FilaEntregas *fila,char *cpfDest, char *nomeDest){
    Entrega *novaE = (Entrega*) malloc(sizeof(Entrega));
    if(novaE==NULL){
        puts("Erro de alocação de memória");
        return NULL;
    }
    novaE->idProd=idProd;idProd++;
    strcpy(novaE->nomeDest,nomeDest);
    strcpy(novaE->cpfDest,cpfDest);
    novaE->ant=NULL;
    novaE->prox=NULL;
    return novaE;
}

void inserirNaFila(FilaEntregas *fila, Entrega *entrega){
    Entrega *entrega = criarEntrega();

}