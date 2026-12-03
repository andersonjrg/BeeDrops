#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

void printL(){
    puts("\n===========================================================");

}

void validation(){
    printf("\t\tValidação de Usuário");
    puts("Insira a opção escolhida:");
    puts("(1) Login");
    puts("(2) Registrar");
    int a;
    scanf("%d", &a);
    switch(a){
        case 1:
            
            break;
        case 2:
            

    }
}
void cadastrarProd(){

}
void cadastrarEntregas(){

}
void cadastrarCargas(){

}
void vendas(){

}
void relatorios(){

}

void printMenu(){
    puts("\n\t\t     Menu Principal\n");
    puts("(1) Registrar/Login");
    puts("(2) Cadastrar Produtos");
    puts("(3) Cadastrar Entregas");
    puts("(4) Cadastrar Cargas");
    puts("(5) Vitrine de Vendas");
    puts("(6) Relatórios");
    puts("(7) Sair");
    printL();

    int a;
    scanf("%d", &a);

    switch(a){
        case 1:
            system("cls");
            validation();
            break;
        case 2:
            cadastrarProd();
            break;
        case 3:
            cadastrarEntregas();
            break;
        case 4:
            cadastrarCargas();
            break;
        case 5:
            vendas();
            break;
        case 6:
            relatorios();
            break;
        case 7:
            puts("");
            puts("Opção 7 escolhida: Saindo do sistema...\n");
            break;
        default:
            printf("Opção inválida! Insira somente o número da opção desejada\n");
    }
    
    
}

int main(){
    setlocale(LC_ALL, "pt-BR.UTF8");

    printL();
    puts("\n\t\t\tBeeDrop");
    printL();
    while(true){
        printMenu();
    }


}