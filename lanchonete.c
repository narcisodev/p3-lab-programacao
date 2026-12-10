#include <stdio.h>
#include <string.h>

struct produto {
    int codigo;
    char nome[30];
    float preco;
};

struct pedido {
    int numero;
    char cliente[50];
    int quantidades[8];
    int pagamento;
    float total;
    int status;
};

struct produto cardapio[8] = {
    {1, "X-Burguer", 15.00},
    {2, "X-Salada", 17.00},
    {3, "X-Bacon", 20.00},
    {4, "Cachorro-quente", 10.00},
    {5, "Batata frita", 12.00},
    {6, "Refrigerante lata", 6.00},
    {7, "Suco natural", 8.00},
    {8, "Milk-shake", 14.00}
};

char nomesStatus[4][15] = {"Em preparo", "Pronto", "Entregue", "Cancelado"};
char nomesPagamento[3][15] = {"Dinheiro", "Cartao", "Pix"};

void limparBuffer() {
    int c = getchar();

    while (c != '\n' && c != EOF) {
        c = getchar();
    }
}

int lerInteiro(char mensagem[], int minimo, int maximo) {
    int valor;
    int lidos;

    do {
        printf("%s", mensagem);
        valor = minimo - 1;
        lidos = scanf("%d", &valor);
        if (lidos == EOF) {
            return minimo;
        }
        limparBuffer();

        if (valor < minimo || valor > maximo) {
            printf("Valor invalido.\n");
        }
    } while (valor < minimo || valor > maximo);

    return valor;
}

void lerNome(char nome[]) {
    printf("Nome do cliente: ");
    scanf(" %49[^\n]", nome);
    limparBuffer();
}

void mostrarCardapio() {
    int i;

    printf("\n--------------- CARDAPIO ---------------\n");
    for (i = 0; i < 8; i++) {
        printf("%d  %-20s R$ %6.2f\n", cardapio[i].codigo, cardapio[i].nome,
               cardapio[i].preco);
    }
}

float calcularTotal(struct pedido *p) {
    float total = 0;
    int i;

    for (i = 0; i < 8; i++) {
        total = total + p->quantidades[i] * cardapio[i].preco;
    }
    return total;
}

void mostrarPedido(struct pedido *p) {
    int i;

    printf("\nPedido %d - %s\n", p->numero, p->cliente);
    for (i = 0; i < 8; i++) {
        if (p->quantidades[i] > 0) {
            printf("  %2d x %s\n", p->quantidades[i], cardapio[i].nome);
        }
    }
    printf("  Total: R$ %.2f\n", p->total);
    printf("  Pagamento: %s\n", nomesPagamento[p->pagamento - 1]);
    printf("  Status: %s\n", nomesStatus[p->status - 1]);
}

void escreverPedido(FILE *arquivo, struct pedido *p) {
    int i;

    fprintf(arquivo, "%d %d %d %.2f", p->numero, p->status, p->pagamento,
            p->total);
    for (i = 0; i < 8; i++) {
        fprintf(arquivo, " %d", p->quantidades[i]);
    }
    fprintf(arquivo, " %s\n", p->cliente);
}

void acrescentarNoArquivo(struct pedido *p) {
    FILE *arquivo = fopen("pedidos.txt", "a");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }
    escreverPedido(arquivo, p);
    fclose(arquivo);
}

void regravarArquivo(struct pedido pedidos[], int total) {
    FILE *arquivo = fopen("pedidos.txt", "w");
    int i;

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }
    for (i = 0; i < total; i++) {
        escreverPedido(arquivo, &pedidos[i]);
    }
    fclose(arquivo);
}

int carregarPedidos(struct pedido pedidos[]) {
    FILE *arquivo = fopen("pedidos.txt", "r");
    struct pedido p;
    int total = 0;
    int i;

    if (arquivo == NULL) {
        return 0;
    }

    while (total < 50 && fscanf(arquivo, "%d %d %d %f", &p.numero, &p.status,
                                &p.pagamento, &p.total) == 4) {
        for (i = 0; i < 8; i++) {
            fscanf(arquivo, "%d", &p.quantidades[i]);
        }
        fscanf(arquivo, " %49[^\n]", p.cliente);

        pedidos[total] = p;
        total++;
    }

    fclose(arquivo);
    return total;
}

void novoPedido(struct pedido pedidos[], int *total) {
    struct pedido p = {0};
    int codigo;
    int quantidade;

    if (*total == 50) {
        printf("\nLimite de pedidos atingido.\n");
        return;
    }

    p.numero = *total + 1;
    p.status = 1;

    printf("\n--- NOVO PEDIDO %d ---\n", p.numero);
    lerNome(p.cliente);
    mostrarCardapio();

    do {
        codigo = lerInteiro("\nCodigo do produto (0 para terminar): ", 0, 8);
        if (codigo != 0) {
            quantidade = lerInteiro("Quantidade: ", 1, 99);
            p.quantidades[codigo - 1] = p.quantidades[codigo - 1] + quantidade;
        }
    } while (codigo != 0);

    p.total = calcularTotal(&p);
    if (p.total == 0) {
        printf("Nenhum item escolhido. Pedido descartado.\n");
        return;
    }

    p.pagamento = lerInteiro("\nPagamento (1-Dinheiro, 2-Cartao, 3-Pix): ", 1, 3);

    mostrarPedido(&p);
    if (lerInteiro("\nConfirmar pedido? (1-Sim, 0-Nao): ", 0, 1) == 0) {
        printf("Pedido descartado.\n");
        return;
    }

    pedidos[*total] = p;
    *total = *total + 1;
    acrescentarNoArquivo(&p);
    printf("Pedido %d registrado.\n", p.numero);
}

void listarPedidos(struct pedido pedidos[], int total) {
    int i;

    if (total == 0) {
        printf("\nNenhum pedido registrado.\n");
        return;
    }

    printf("\n%-4s %-25s %-12s %s\n", "No", "Cliente", "Status", "Total");
    for (i = 0; i < total; i++) {
        printf("%-4d %-25s %-12s R$ %.2f\n", pedidos[i].numero,
               pedidos[i].cliente, nomesStatus[pedidos[i].status - 1],
               pedidos[i].total);
    }
}

void buscarPedido(struct pedido pedidos[], int total) {
    char nome[50];
    int encontrados = 0;
    int i;

    if (total == 0) {
        printf("\nNenhum pedido registrado.\n");
        return;
    }

    lerNome(nome);
    for (i = 0; i < total; i++) {
        if (strcmp(pedidos[i].cliente, nome) == 0) {
            mostrarPedido(&pedidos[i]);
            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("Nenhum pedido encontrado.\n");
    }
}

void atualizarStatus(struct pedido pedidos[], int total) {
    int numero;
    int status;
    int i;

    if (total == 0) {
        printf("\nNenhum pedido registrado.\n");
        return;
    }

    numero = lerInteiro("\nNumero do pedido: ", 1, total);
    i = numero - 1;
    mostrarPedido(&pedidos[i]);

    if (pedidos[i].status == 3) {
        printf("Este pedido ja foi entregue e nao pode ser alterado.\n");
        return;
    } else if (pedidos[i].status == 4) {
        printf("Este pedido foi cancelado e nao pode ser alterado.\n");
        return;
    }

    status = lerInteiro("\nNovo status (1-Em preparo, 2-Pronto, 3-Entregue, "
                        "4-Cancelado, 0-Voltar): ", 0, 4);
    if (status != 0) {
        pedidos[i].status = status;
        regravarArquivo(pedidos, total);
        printf("Status atualizado.\n");
    }
}

void gerarRelatorio(struct pedido pedidos[], int total) {
    int vendas[8][3] = {0};
    float faturamento = 0;
    int maisVendido = 0;
    int maiorQuantidade = 0;
    int soma;
    int i;
    int j;

    for (i = 0; i < total; i++) {
        if (pedidos[i].status != 4) {
            for (j = 0; j < 8; j++) {
                vendas[j][pedidos[i].pagamento - 1] += pedidos[i].quantidades[j];
            }
            faturamento = faturamento + pedidos[i].total;
        }
    }

    printf("\n------------- RELATORIO DE VENDAS -------------\n");
    printf("%-20s %8s %8s %8s\n", "Produto", "Dinheiro", "Cartao", "Pix");

    for (i = 0; i < 8; i++) {
        soma = 0;
        printf("%-20s", cardapio[i].nome);
        for (j = 0; j < 3; j++) {
            printf(" %8d", vendas[i][j]);
            soma = soma + vendas[i][j];
        }
        printf("\n");

        if (soma > maiorQuantidade) {
            maiorQuantidade = soma;
            maisVendido = i;
        }
    }

    printf("\nFaturamento total: R$ %.2f\n", faturamento);
    if (maiorQuantidade > 0) {
        printf("Produto mais vendido: %s (%d unidades)\n",
               cardapio[maisVendido].nome, maiorQuantidade);
    }
}

int main() {
    struct pedido pedidos[50];
    int total;
    int opcao;

    total = carregarPedidos(pedidos);

    do {
        printf("\n=========== LANCHONETE ===========\n");
        printf("1 - Ver cardapio\n");
        printf("2 - Novo pedido\n");
        printf("3 - Listar pedidos\n");
        printf("4 - Buscar pedido por cliente\n");
        printf("5 - Atualizar status\n");
        printf("6 - Relatorio de vendas\n");
        printf("0 - Sair\n");
        opcao = lerInteiro("Opcao: ", 0, 6);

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
                buscarPedido(pedidos, total);
                break;
            case 5:
                atualizarStatus(pedidos, total);
                break;
            case 6:
                gerarRelatorio(pedidos, total);
                break;
            case 0:
                printf("Ate logo!\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}
