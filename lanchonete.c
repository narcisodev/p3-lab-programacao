#include <stdio.h>

typedef struct {
    char nome[30];
    float preco;
} Produto;

typedef struct {
    char cliente[30];
    int produto;
    int quantidade;
    float total;
} Pedido;

Produto cardapio[4] = {
    {"X-Burguer", 15.00},
    {"Cachorro-quente", 10.00},
    {"Batata frita", 12.00},
    {"Refrigerante", 6.00}
};

void limparBuffer() {
    int c = getchar();

    while (c != '\n' && c != EOF) {
        c = getchar();
    }
}

int lerNumero() {
    int numero = -1;

    if (scanf("%d", &numero) == EOF) {
        return 0;
    }
    limparBuffer();
    return numero;
}

void mostrarCardapio() {
    int i;

    printf("\n--- CARDAPIO ---\n");
    for (i = 0; i < 4; i++) {
        printf("%d - %-18s R$ %.2f\n", i + 1, cardapio[i].nome,
               cardapio[i].preco);
    }
}

void calcularTotal(Pedido *p) {
    p->total = p->quantidade * cardapio[p->produto - 1].preco;
}

void salvarPedido(Pedido *p) {
    FILE *arquivo = fopen("pedidos.txt", "a");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }
    fprintf(arquivo, "%d %d %.2f %s\n", p->produto, p->quantidade, p->total,
            p->cliente);
    fclose(arquivo);
}

int carregarPedidos(Pedido pedidos[]) {
    FILE *arquivo = fopen("pedidos.txt", "r");
    Pedido p;
    int total = 0;

    if (arquivo == NULL) {
        return 0;
    }

    while (total < 50 && fscanf(arquivo, "%d %d %f %29[^\n]", &p.produto,
                                &p.quantidade, &p.total, p.cliente) == 4) {
        pedidos[total] = p;
        total++;
    }

    fclose(arquivo);
    return total;
}

void novoPedido(Pedido pedidos[], int *total) {
    Pedido p;

    if (*total == 50) {
        printf("\nLimite de pedidos atingido.\n");
        return;
    }

    printf("\nNome do cliente: ");
    scanf(" %29[^\n]", p.cliente);
    limparBuffer();

    mostrarCardapio();
    printf("Codigo do produto: ");
    p.produto = lerNumero();
    printf("Quantidade: ");
    p.quantidade = lerNumero();

    if (p.produto < 1 || p.produto > 4) {
        printf("Codigo invalido. Pedido nao registrado.\n");
    } else if (p.quantidade < 1) {
        printf("Quantidade invalida. Pedido nao registrado.\n");
    } else {
        calcularTotal(&p);
        pedidos[*total] = p;
        *total = *total + 1;
        salvarPedido(&p);
        printf("Pedido registrado. Total: R$ %.2f\n", p.total);
    }
}

void listarPedidos(Pedido pedidos[], int total) {
    int i;

    if (total == 0) {
        printf("\nNenhum pedido registrado.\n");
        return;
    }

    printf("\n--- PEDIDOS ---\n");
    for (i = 0; i < total; i++) {
        printf("%d - %s: %d x %s = R$ %.2f\n", i + 1, pedidos[i].cliente,
               pedidos[i].quantidade, cardapio[pedidos[i].produto - 1].nome,
               pedidos[i].total);
    }
}

void mostrarRelatorio(Pedido pedidos[], int total) {
    float resumo[4][2] = {0}; /* coluna 0: unidades, coluna 1: valor */
    float faturamento = 0;
    int linha;
    int i;
    FILE *arquivo;

    for (i = 0; i < total; i++) {
        linha = pedidos[i].produto - 1;
        resumo[linha][0] = resumo[linha][0] + pedidos[i].quantidade;
        resumo[linha][1] = resumo[linha][1] + pedidos[i].total;
        faturamento = faturamento + pedidos[i].total;
    }

    arquivo = fopen("relatorio.txt", "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }

    printf("\n--- RELATORIO DE VENDAS ---\n");
    for (i = 0; i < 4; i++) {
        printf("%-18s %3.0f unidades   R$ %.2f\n", cardapio[i].nome,
               resumo[i][0], resumo[i][1]);
        fprintf(arquivo, "%-18s %3.0f unidades   R$ %.2f\n", cardapio[i].nome,
                resumo[i][0], resumo[i][1]);
    }
    printf("Faturamento total: R$ %.2f\n", faturamento);
    fprintf(arquivo, "Faturamento total: R$ %.2f\n", faturamento);
    fclose(arquivo);
}

int main() {
    Pedido pedidos[50];
    int total;
    int opcao;

    total = carregarPedidos(pedidos);

    do {
        printf("\n===== LANCHONETE =====\n");
        printf("1 - Ver cardapio\n");
        printf("2 - Novo pedido\n");
        printf("3 - Listar pedidos\n");
        printf("4 - Relatorio de vendas\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        opcao = lerNumero();

        switch (opcao) {
            case 1:
                mostrarCardapio();
                break;
            case 2:
                novoPedido(pedidos, &total);
                break;
            case 3:
                listarPedidos(pedidos, total);
                break;
            case 4:
                mostrarRelatorio(pedidos, total);
                break;
            case 0:
                printf("Ate logo!\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    return 0;
}
