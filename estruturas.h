#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H

typedef struct Produto{
    int id;
    char nome[50];
    double valor;
    struct Produto *ant,*prox;
}Produto;

typedef struct Entrega{
    int idProd;
    char cpfDest[12];
    char nomeDest[50];
    struct Entrega *prox; 
}Entrega;

typedef struct FilaEntregas{
    struct Entrega *frente,*tras;
}FilaEntregas;

#endif