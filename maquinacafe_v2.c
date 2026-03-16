/*
    Máquina de Café - Vending Machine
    Autor(es): Martim Carona e José David, TGPSI, Nº 16 e Nº 14
*/

#include <stdio.h>
#include <string.h>
#include <math.h>

#define MAX_PRODUTOS 10
#define MAX_STOCK 12
#define PIN 1234

// ---- PROTOTIPOS ----
void mostrarMenu(char produtos[][30], int precos[], int stock[]);
int validarMoeda(int valor);
int receberPagamento(int preco);
void mostrarResumo(int vendidos[], float faturado);
void modoGestao(char produtos[][30], int precos[], int stock[]);
int validarPIN();

// ---- FUNCAO PRINCIPAL ----
int main() {

    char produtos[MAX_PRODUTOS][30] = {
        "Cafe Longo","Cafe Curto","Cafe Pingado","Cappuccino","Chocolate",
        "Galao","Cha de Limao","Leite","Mocaccino","Cha Preto"
    };

    int precos[MAX_PRODUTOS] = {70,70,80,95,85,95,60,75,100,65};
    int stock[MAX_PRODUTOS] = {5,5,5,5,5,5,5,5,5,5};
    int vendidos[MAX_PRODUTOS] = {0};

    int opcao;
    float faturado = 0;

    while(1) {

        mostrarMenu(produtos, precos, stock);

        printf("\nEscolha um produto: ");
        scanf("%d",&opcao);

        if(opcao == -99) {
            modoGestao(produtos, precos, stock);
            continue;
        }

        if(opcao < 1 || opcao > MAX_PRODUTOS) {
            printf("Opcao invalida!\n");
            continue;
        }

        int i = opcao - 1;

        if(stock[i] == 0) {
            printf("Produto ESGOTADO!\n");
            continue;
        }

        int preco = precos[i];

        printf("Preco: %d centimos\n",preco);

        int pago = receberPagamento(preco);

        if(pago == -1) {
            printf("Operacao cancelada.\n");
            continue;
        }

        if(pago > preco) {
            printf("Troco: %d centimos\n",pago-preco);
        }

        stock[i]--;
        vendidos[i]++;
        faturado += (float)preco/100;

        printf("A preparar %s...\n",produtos[i]);

        char talao;
        printf("Deseja talao? (s/n): ");
        scanf(" %c",&talao);

        if(talao == 's' || talao == 'S') {
            printf("\n---- TALAO ----\n");
            printf("Produto: %s\n",produtos[i]);
            printf("Preco: %.2f euros\n",(float)preco/100);
            printf("----------------\n");
        }
    }

    mostrarResumo(vendidos,faturado);

    return 0;
}

// ---- MENU ----
void mostrarMenu(char produtos[][30], int precos[], int stock[]) {

    printf("\n=== BYTE COFFEE ===\n");

    for(int i=0;i<MAX_PRODUTOS;i++) {

        if(stock[i]==0)
            printf("%d - %s --- ESGOTADO\n",i+1,produtos[i]);
        else
            printf("%d - %s --- %.2f€\n",i+1,produtos[i],precos[i]/100.0);

    }

}

// ---- VALIDAR MOEDA ----
int validarMoeda(int valor) {

    if(valor==5 || valor==10 || valor==20 || valor==50 || valor==100 || valor==200)
        return 1;

    return 0;
}

// ---- PAGAMENTO ----
int receberPagamento(int preco) {

    int soma = 0;
    float moeda;

    printf("Moedas aceites: 0.05 0.10 0.20 0.50 1 2\n");

    while(soma < preco) {

        printf("Inserir moeda (0 cancela): ");
        scanf("%f",&moeda);

        if(moeda == 0) {
            printf("Devolvido: %d centimos\n",soma);
            return -1;
        }

        int valor = (int)round(moeda * 100);

        if(validarMoeda(valor)) {

            soma += valor;
            printf("Total: %d centimos\n",soma);

        } else {
            printf("Moeda nao aceite!\n");
        }
    }

    return soma;
}

// ---- MODO GESTAO ----
void modoGestao(char produtos[][30], int precos[], int stock[]) {

    if(!validarPIN()) {
        printf("PIN incorreto!\n");
        return;
    }

    int op;

    do {

        printf("\n=== MODO GESTAO ===\n");
        printf("1 - Alterar nome produto\n");
        printf("2 - Alterar preco\n");
        printf("3 - Alterar stock\n");
        printf("0 - Sair\n");

        scanf("%d",&op);

        int i;

        switch(op) {

        case 1:
            printf("Produto (1-10): ");
            scanf("%d",&i);
            printf("Novo nome: ");
            scanf("%s",produtos[i-1]);
            break;

        case 2:
            printf("Produto (1-10): ");
            scanf("%d",&i);
            printf("Novo preco (centimos): ");
            scanf("%d",&precos[i-1]);
            break;

        case 3:
            printf("Produto (1-10): ");
            scanf("%d",&i);
            printf("Novo stock (max %d): ",MAX_STOCK);
            scanf("%d",&stock[i-1]);
            break;
        }

    } while(op!=0);
}

// ---- VALIDAR PIN ----
int validarPIN() {

    int pin;

    printf("Introduza PIN: ");
    scanf("%d",&pin);

    if(pin == PIN)
        return 1;

    return 0;
}

// ---- RESUMO ----
void mostrarResumo(int vendidos[], float faturado) {

    printf("\n---- RELATORIO ----\n");

    for(int i=0;i<MAX_PRODUTOS;i++)
        printf("Produto %d vendidos: %d\n",i+1,vendidos[i]);

    printf("Total faturado: %.2f euros\n",faturado);
}