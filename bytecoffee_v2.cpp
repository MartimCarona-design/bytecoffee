/*
    Máquina de Café - Vending Machine
    Autor(es): Exemplo - Martim Carona e José David, TGPSI, Nº 16 e Nº 14
*/

#include <iostream>
#include <string>
#include <vector>

const int MAX_PRODUTOS = 10;
const int MAX_STOCK = 12;
const int PIN = 1234;

struct Produto {
    std::string nome;
    int preco;
    int stock;
    int vendidos;
};

// ---- PROTOTIPOS ----
void mostrarMenu(const std::vector<Produto>& produtos);
int validarMoeda(int valor);
int receberPagamento(int preco);
void mostrarResumo(const std::vector<Produto>& produtos, float faturado);
void modoGestao(std::vector<Produto>& produtos);
bool validarPIN();

// ---- FUNCAO PRINCIPAL ----
int main() {

    std::vector<Produto> produtos = {
        {"Cafe Longo", 70, 5, 0},
        {"Cafe Curto", 70, 5, 0},
        {"Cafe Pingado", 80, 5, 0},
        {"Cappuccino", 95, 5, 0},
        {"Chocolate", 85, 5, 0},
        {"Galao", 95, 5, 0},
        {"Cha de Limao", 60, 5, 0},
        {"Leite", 75, 5, 0},
        {"Mocaccino", 100, 5, 0},
        {"Cha Preto", 65, 5, 0}
    };

    float faturado = 0.0f;

    while (true) {

        mostrarMenu(produtos);

        std::cout << "\nEscolha um produto: ";
        int opcao;
        std::cin >> opcao;

        if (opcao == -99) {
            modoGestao(produtos);
            continue;
        }

        if (opcao < 1 || opcao > MAX_PRODUTOS) {
            std::cout << "Opcao invalida!\n";
            continue;
        }

        int i = opcao - 1;

        if (produtos[i].stock == 0) {
            std::cout << "Produto ESGOTADO!\n";
            continue;
        }

        int preco = produtos[i].preco;

        std::cout << "Preco: " << preco << " centimos\n";

        int pago = receberPagamento(preco);

        if (pago == -1) {
            std::cout << "Operacao cancelada.\n";
            continue;
        }

        if (pago > preco) {
            std::cout << "Troco: " << (pago - preco) << " centimos\n";
        }

        produtos[i].stock--;
        produtos[i].vendidos++;
        faturado += static_cast<float>(preco) / 100.0f;

        std::cout << "A preparar " << produtos[i].nome << "...\n";

        char talao;
        std::cout << "Deseja talao? (s/n): ";
        std::cin >> talao;

        if (talao == 's' || talao == 'S') {
            std::cout << "\n---- TALAO ----\n";
            std::cout << "Produto: " << produtos[i].nome << "\n";
            std::cout << "Preco: " << (static_cast<float>(preco) / 100.0f) << " euros\n";
            std::cout << "----------------\n";
        }

    }

    mostrarResumo(produtos, faturado);

    return 0;
}

// ---- MENU ----
void mostrarMenu(const std::vector<Produto>& produtos) {

    std::cout << "\n=== BYTE COFFEE ===\n";

    for (size_t i = 0; i < produtos.size(); i++) {

        if (produtos[i].stock == 0)
            std::cout << (i + 1) << " - " << produtos[i].nome << " --- ESGOTADO\n";
        else
            std::cout << (i + 1) << " - " << produtos[i].nome << " --- " << (produtos[i].preco / 100.0f) << "€\n";

    }

    std::cout << "-99 - Gestao\n";
}

// ---- VALIDAR MOEDA ----
int validarMoeda(int valor) {

    if (valor == 5 || valor == 10 || valor == 20 || valor == 50 || valor == 100 || valor == 200)
        return 1;

    return 0;
}

// ---- PAGAMENTO ----
int receberPagamento(int preco) {

    int soma = 0;
    int moeda;

    while (soma < preco) {

        std::cout << "Inserir moeda (0 cancela): ";
        std::cin >> moeda;

        if (moeda == 0) {
            std::cout << "Devolvido: " << soma << " centimos\n";
            return -1;
        }

        if (validarMoeda(moeda)) {

            soma += moeda;
            std::cout << "Total: " << soma << " centimos\n";

        } else {
            std::cout << "Moeda nao aceite!\n";
        }
    }

    return soma;
}

// ---- MODO GESTAO ----
void modoGestao(std::vector<Produto>& produtos) {

    if (!validarPIN()) {
        std::cout << "PIN incorreto!\n";
        return;
    }

    int op;

    do {

        std::cout << "\n=== MODO GESTAO ===\n";
        std::cout << "1 - Alterar nome produto\n";
        std::cout << "2 - Alterar preco\n";
        std::cout << "3 - Alterar stock\n";
        std::cout << "0 - Sair\n";

        std::cin >> op;

        int i;

        switch (op) {

        case 1:
            std::cout << "Produto (1-10): ";
            std::cin >> i;
            i--; // adjust to 0-based
            std::cout << "Novo nome: ";
            std::cin.ignore(); // to handle newline
            std::getline(std::cin, produtos[i].nome);
            break;

        case 2:
            std::cout << "Produto (1-10): ";
            std::cin >> i;
            i--;
            std::cout << "Novo preco (centimos): ";
            std::cin >> produtos[i].preco;
            break;

        case 3:
            std::cout << "Produto (1-10): ";
            std::cin >> i;
            i--;
            std::cout << "Novo stock (max " << MAX_STOCK << "): ";
            std::cin >> produtos[i].stock;
            break;
        }

    } while (op != 0);
}

// ---- VALIDAR PIN ----
bool validarPIN() {

    int pin;

    std::cout << "Introduza PIN: ";
    std::cin >> pin;

    return (pin == PIN);
}

// ---- RESUMO ----
void mostrarResumo(const std::vector<Produto>& produtos, float faturado) {

    std::cout << "\n---- RELATORIO ----\n";

    for (size_t i = 0; i < produtos.size(); i++)
        std::cout << "Produto " << (i + 1) << " vendidos: " << produtos[i].vendidos << "\n";

    std::cout << "Total faturado: " << faturado << " euros\n";
}