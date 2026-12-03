#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include "estruturas.h"

void printL(){
    puts("\n===========================================================");
}

void validation(int *logado, char *userCad, char *senhaCad){
    char user[30];
    char senha[30];

    printf("\t\tValidação de Usuário\n");
    puts("Insira a opção escolhida:");
    puts("(1) Login");
    puts("(2) Registrar");
    int a;
    scanf("%d", &a);

    switch(a){
        case 1:
            puts("Usuário: ");
            scanf(" %29[^\n]", user);
            puts("Senha: ");
            scanf(" %29[^\n]", senha);
            if(strcmp(user, userCad) == 0 && strcmp(senha, senhaCad) == 0){
                *logado = 1;
                puts("Login realizado com sucesso!");
            }else{
                puts("Usuário ou senha incorretos!");
            }
            break;
        case 2:
            puts("Novo usuário: ");
            scanf(" %29[^\n]", userCad);
            puts("Nova senha: ");
            scanf(" %29[^\n]", senhaCad);
            *logado = 1;
            puts("Usuário registrado e logado com sucesso!");
            break;
        default:
            puts("Opção inválida!");
    }
}

void cadastrarProd(Produto **listaProdutos){
    char nome[50];
    double valor;

    puts("Nome do produto: ");
    scanf(" %49[^\n]", nome);

    puts("Valor: ");
    scanf("%lf", &valor);

    Produto *novo = criarProduto(nome, valor);
    if(novo != NULL){
        inserirProduto(listaProdutos, novo);
        puts("Produto inserido com sucesso!");
    }
}

void cadastrarEntregas(FilaEntregas *filaGeral, Produto *listaProdutos){
    if(listaProdutos == NULL){
        puts("Nenhum produto cadastrado! Cadastre um produto primeiro.");
        return;
    }

    int idProd;
    char cpfDest[12];
    char nomeDest[50];

    listarProdutos(listaProdutos);
    puts("Digite o ID do produto para entrega: ");
    scanf("%d", &idProd);

    Produto *prodEncontrado = buscarProdutoId(listaProdutos, idProd);
    if(prodEncontrado == NULL){
        return;
    }

    puts("Nome do destinatário: ");
    scanf(" %49[^\n]", nomeDest);

    puts("CPF do destinatário (apenas números): ");
    scanf(" %11[^\n]", cpfDest);

    Entrega *novaE = criarEntrega(cpfDest, nomeDest, prodEncontrado);
    if(novaE != NULL){
        enfileirarEntrega(filaGeral, novaE);
        puts("Entrega adicionada à fila geral com sucesso!");
    }
}

void cadastrarCargas(Carga **arvoreCargas){
    int idCarga;
    char diaSaida[11];

    puts("ID da Carga: ");
    scanf("%d", &idCarga);

    puts("Data de saída do caminhão (DD/MM/AAAA): ");
    scanf(" %10[^\n]", diaSaida);

    Carga *novaC = criarCarga(idCarga, diaSaida);
    if(novaC != NULL){
        *arvoreCargas = inserirCarga(*arvoreCargas, novaC);
        puts("Operação de carga finalizada!");
    }
}

void vendas(FilaEntregas *filaGeral, Carga *arvoreCargas){
    if(filaVazia(filaGeral)){
        puts("Nenhuma entrega pendente na fila geral.");
        return;
    }
    if(arvoreCargas == NULL){
        puts("Nenhuma carga cadastrada para despachar entregas.");
        return;
    }

    int idCarga;
    puts("Cargas disponíveis:");
    listarCargasEmOrdem(arvoreCargas);

    puts("Digite o ID da carga para alocar a próxima entrega da fila: ");
    scanf("%d", &idCarga);

    Carga *cargaDestino = buscarCargaId(arvoreCargas, idCarga);
    if(cargaDestino == NULL){
        puts("Carga não encontrada!");
        return;
    }

    Entrega *entregaDespachada = desinfileirarEntrega(filaGeral);
    if(entregaDespachada != NULL){
        enfileirarEntrega(cargaDestino->entregasDaCarga, entregaDespachada);
        printf("Entrega do destinatário %s alocada na Carga %d!\n", entregaDespachada->nomeDest, idCarga);
    }
}

void relatorios(Produto *listaProdutos, FilaEntregas *filaGeral, Carga *arvoreCargas){
    puts("\n\t\t     Relatórios\n");
    puts("(1) Listar Produtos");
    puts("(2) Listar Fila Geral de Entregas");
    puts("(3) Listar Cargas e suas Entregas (Em Ordem)");
    printL();

    int op;
    scanf("%d", &op);

    switch(op){
        case 1:
            if(listaProdutos == NULL){
                puts("Nenhum produto cadastrado.");
            }else{
                listarProdutos(listaProdutos);
            }
            break;
        case 2:
            listarFilaEntregas(filaGeral);
            break;
        case 3:
            if(arvoreCargas == NULL){
                puts("Nenhuma carga cadastrada.");
            }else{
                listarCargasEmOrdem(arvoreCargas);
            }
            break;
        default:
            puts("Opção inválida!");
    }
}

void menu(Produto **listaProdutos, FilaEntregas *filaGeral, Carga **arvoreCargas, int *logado, char *userCad, char *senhaCad){
    puts("\n\t\t     Menu Principal\n");
    puts("(1) Registrar/Login");
    puts("(2) Cadastrar Produtos");
    puts("(3) Cadastrar Entregas");
    puts("(4) Cadastrar Cargas");
    puts("(5) Registro de Vendas");
    puts("(6) Relatórios");
    puts("(7) Sair");
    printL();

    int a;
    scanf("%d", &a);

    if(a >= 2 && a <= 6 && !(*logado)){
        puts("Acesso negado! Faça login ou registre-se na opção (1) primeiro.");
        return;
    }

    switch(a){
        case 1:
            system("cls");
            validation(logado, userCad, senhaCad);
            break;
        case 2:
            cadastrarProd(listaProdutos);
            break;
        case 3:
            cadastrarEntregas(filaGeral, *listaProdutos);
            break;
        case 4:
            cadastrarCargas(arvoreCargas);
            break;
        case 5:
            vendas(filaGeral, *arvoreCargas);
            break;
        case 6:
            relatorios(*listaProdutos, filaGeral, *arvoreCargas);
            break;
        case 7:
            puts("");
            puts("Opção 7 escolhida: Saindo do sistema...\n");
            exit(0);
        default:
            printf("Opção inválida! Insira somente o número da opção desejada\n");
    }
}

int main(){
    setlocale(LC_ALL, "pt-BR.UTF8");

    Produto *listaProdutos = NULL;
    FilaEntregas filaGeral;
    inicializarFila(&filaGeral);
    Carga *arvoreCargas = NULL;

    int logado = 0;
    char userCad[30] = "admin";
    char senhaCad[30] = "1234";

    printL();
    puts("\n\t\t\tBeeDrop");
    printL();
    while(1){
        menu(&listaProdutos, &filaGeral, &arvoreCargas, &logado, userCad, senhaCad);
    }

    return 0;
}