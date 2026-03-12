/*
    Máquina de Café - Vending Machine
    Autor(es): Exemplo - Martim Carona e José David, TGPSI, Nº 16 e Nº 14
*/

#include <stdio.h>

// ---- PROTÓTIPOS ----
void mostrarMenu();
int validarMoeda(int valor);
int receberPagamento(int preco);
void mostrarResumo(int totalVendas[], float faturado);

// ---- FUNÇÃO PRINCIPAL ----
int main() {
    int opcao = 0;
    int preco = 0;
    int totalVendas[7] = {0};
    float faturado = 0.0;
    int precos[7] = {70, 70, 80, 95, 85, 95, 60};

    do {
        mostrarMenu();
        printf("\nEscolha um produto: ");

        if (scanf("%d", &opcao) != 1) {
            while (getchar() != '\n');
            printf("Entrada invalida!\n");
            continue;
        }

        if (opcao >= 1 && opcao <= 7) {
            preco = precos[opcao - 1];
            printf("Produto custa %d centimos.\n", preco);

            int pago = receberPagamento(preco);

            totalVendas[opcao - 1]++;
            faturado += (float)preco / 100.0;

            if (pago > preco) {
                int troco = pago - preco;
                printf("Troco: %d centimos.\n", troco);
            }

            printf("A preparar o produto...\n\n");
        }
        else if (opcao != -99) {
            printf("Opcao invalida.\n");
        }

    } while (opcao != -99);

    mostrarResumo(totalVendas, faturado);

    return 0;
}

// ---- FUNÇÃO: MOSTRAR MENU ----
void mostrarMenu() {
    printf("\n=== MAQUINA DE CAFE ===\n");
    printf("1 - Cafe Longo - 70c\n");
    printf("2 - Cafe Curto - 70c\n");
    printf("3 - Cafe Pingado - 80c\n");
    printf("4 - Cappuccino - 95c\n");
    printf("5 - Chocolate - 85c\n");
    printf("6 - Galao - 95c\n");
    printf("7 - Cha de Limao - 60c\n");
    printf("-99 - Desligar\n");
}

// ---- FUNÇÃO: VALIDAR MOEDAS ----
int validarMoeda(int valor) {
    if (valor == 5 || valor == 10 || valor == 20 || valor == 50 || valor == 100 || valor == 200) {
        return 1;
    }
    return 0;
}

// ---- FUNÇÃO: RECEBER PAGAMENTO (ACEITA 0,20 / 0.20) ----
int receberPagamento(int preco) {
    int soma = 0;
    char buffer[20];
    float moedaFloat;
    int moedaCent;

    while (soma < preco) {
        printf("Introduza moeda (ex: 0,20 ou 0.20 ou 1 ou 2): ");

        if (scanf("%s", buffer) != 1) {
            while (getchar() != '\n');
            printf("Entrada invalida!\n");
            continue;
        }

        // Substituir virgula por ponto
        for (int i = 0; buffer[i] != '\0'; i++) {
            if (buffer[i] == ',')
                buffer[i] = '.';
        }

        // Converter para float
        if (sscanf(buffer, "%f", &moedaFloat) != 1) {
            printf("Formato invalido!\n");
            continue;
        }

        // Converter para centimos
        moedaCent = (int)(moedaFloat * 100 + 0.5);

        if (validarMoeda(moedaCent)) {
            soma += moedaCent;
            printf("Total inserido: %d centimos\n", soma);
        } else {
            printf("Moeda nao aceita!\n");
        }
    }

    return soma;
}

// ---- FUNÇÃO: RESUMO FINAL ----
void mostrarResumo(int totalVendas[], float faturado) {
    printf("\n=== MAQUINA DESLIGADA ===\n");
    printf("---- RESUMO DE VENDAS ----\n");

    for (int i = 0; i < 7; i++) {
        printf("Produto %d vendidos: %d\n", i+1, totalVendas[i]);
    }

    printf("\nTotal faturado: %.2f euros\n", faturado);
}
