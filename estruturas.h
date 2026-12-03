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

//Produto
Produto* criarProduto(char *nome, double valor);
void inserirProduto(Produto **inicio, Produto *novoP);
void listarProdutos(Produto *inicio);
Produto* removerProdutoId(Produto **inicio, int id);
Produto* buscarProdutoId(Produto *inicio, int id);

//Fila
void inicializarFila(FilaEntregas *fila);
int filaVazia(FilaEntregas *fila);
Entrega* criarEntrega(char *cpfDest, char *nomeDest, Produto *produto);
void enfileirarEntrega(FilaEntregas *fila, Entrega *entrega);
Entrega* desinfileirarEntrega(FilaEntregas *fila);
void listarFilaEntregas(FilaEntregas *fila);

//Carga
Carga* criarCarga(int idCarga, char *diaSaida);
Carga* inserirCarga(Carga *raiz, Carga *novaC);
Carga* buscarCargaId(Carga *raiz, int idCarga);
void listarCargasEmOrdem(Carga *raiz);
#endif