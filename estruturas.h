#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H

typedef struct Produto{
    int idProd;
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

typedef struct Carga{
    int idCarga;
    char diaSaidaCaminhao[11];
    FilaEntregas *entregasDaCarga;
    struct Carga *esq,*dir;
}Carga;


//Fila
void inicializarFila(FilaEntregas *fila);
void listarFilaEntregas(FilaEntregas *fila);
#endif