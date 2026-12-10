/*
 * Sistema de Pedidos de Lanchonete
 * Trabalho de Laboratorio de Programacao
 *
 * Compilar: gcc lanchonete.c -o lanchonete -Wall -Wextra
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARQUIVO_PEDIDOS "pedidos.txt"
#define NUM_PRODUTOS 8
#define NUM_PAGAMENTOS 3
#define MAX_PEDIDOS 50
#define MAX_QUANTIDADE 99
#define TAM_NOME 50

#define EM_PREPARO 1
#define PRONTO 2
#define ENTREGUE 3
#define CANCELADO 4

typedef struct {
    int codigo;
    char nome[TAM_NOME];
    float preco;
} Produto;

typedef struct {
    int numero;
    char cliente[TAM_NOME];
    int quantidades[NUM_PRODUTOS]; /* posicao i = produto i do cardapio */
    int formaPagamento;            /* 1 a NUM_PAGAMENTOS */
    float total;
    int status;
} Pedido;

const Produto cardapio[NUM_PRODUTOS] = {
    {1, "X-Burguer", 15.00f},
    {2, "X-Salada", 17.00f},
    {3, "X-Bacon", 20.00f},
    {4, "Cachorro-quente", 10.00f},
    {5, "Batata frita", 12.00f},
    {6, "Refrigerante lata", 6.00f},
    {7, "Suco natural", 8.00f},
    {8, "Milk-shake", 14.00f}
};

/* ---------- Leitura de dados do teclado ---------- */

/* Le uma linha inteira. O que passar do tamanho e descartado. */
void lerTexto(char *destino, int tamanho) {
    int fim;
    int c;

    if (fgets(destino, tamanho, stdin) == NULL) {
        printf("\nEntrada encerrada. Saindo do programa.\n");
        exit(0);
    }

    fim = strcspn(destino, "\n");
    if (destino[fim] == '\n') {
        destino[fim] = '\0';
    } else {
        do {
            c = getchar();
        } while (c != '\n' && c != EOF);
    }
}

/* Repete a pergunta ate receber um numero inteiro dentro do intervalo. */
int lerInteiro(const char *mensagem, int minimo, int maximo) {
    char linha[TAM_NOME];
    char sobra;
    int valor;

    while (1) {
        printf("%s", mensagem);
        lerTexto(linha, TAM_NOME);

        if (sscanf(linha, "%d %c", &valor, &sobra) == 1 &&
            valor >= minimo && valor <= maximo) {
            return valor;
        }
        printf("Valor invalido. Digite um numero de %d a %d.\n", minimo, maximo);
    }
}

/* Le um nome que nao seja vazio, sem espacos no comeco. */
void lerNome(const char *mensagem, char *nome) {
    char linha[TAM_NOME];
    int inicio;

    while (1) {
        printf("%s", mensagem);
        lerTexto(linha, TAM_NOME);

        inicio = 0;
        while (isspace((unsigned char)linha[inicio])) {
            inicio++;
        }

        if (linha[inicio] != '\0') {
            strcpy(nome, linha + inicio);
            return;
        }
        printf("O nome nao pode ficar vazio.\n");
    }
}

/* ---------- Textos e calculos ---------- */

const char *nomeStatus(int status) {
    switch (status) {
        case EM_PREPARO: return "Em preparo";
        case PRONTO:     return "Pronto";
        case ENTREGUE:   return "Entregue";
        case CANCELADO:  return "Cancelado";
        default:         return "Desconhecido";
    }
}

const char *nomePagamento(int forma) {
    switch (forma) {
        case 1:  return "Dinheiro";
        case 2:  return "Cartao";
        case 3:  return "Pix";
        default: return "Desconhecido";
    }
}

float calcularTotal(const Pedido *pedido) {
    float total = 0;
    int i;

    for (i = 0; i < NUM_PRODUTOS; i++) {
        total += pedido->quantidades[i] * cardapio[i].preco;
    }
    return total;
}

void paraMinusculas(const char *origem, char *destino) {
    int i;

    for (i = 0; origem[i] != '\0'; i++) {
        destino[i] = tolower((unsigned char)origem[i]);
    }
    destino[i] = '\0';
}

/* ---------- Arquivo ---------- */

/* Grava um pedido em uma linha do arquivo. O nome fica no final da linha. */
void escreverPedido(FILE *arquivo, const Pedido *pedido) {
    int i;

    fprintf(arquivo, "%d %d %d %.2f", pedido->numero, pedido->status,
            pedido->formaPagamento, pedido->total);
    for (i = 0; i < NUM_PRODUTOS; i++) {
        fprintf(arquivo, " %d", pedido->quantidades[i]);
    }
    fprintf(arquivo, " %s\n", pedido->cliente);
}

/* Modo "a": acrescenta o pedido no fim do arquivo. */
void acrescentarNoArquivo(const Pedido *pedido) {
    FILE *arquivo = fopen(ARQUIVO_PEDIDOS, "a");

    if (arquivo == NULL) {
        printf("ATENCAO: nao foi possivel salvar o pedido no arquivo.\n");
        return;
    }
    escreverPedido(arquivo, pedido);
    if (fclose(arquivo) != 0) {
        printf("ATENCAO: erro ao salvar o pedido no arquivo.\n");
    }
}

/* Modo "w": apaga o conteudo e grava todos os pedidos de novo. */
void regravarArquivo(const Pedido pedidos[], int total) {
    FILE *arquivo = fopen(ARQUIVO_PEDIDOS, "w");
    int i;

    if (arquivo == NULL) {
        printf("ATENCAO: nao foi possivel atualizar o arquivo.\n");
        return;
    }
    for (i = 0; i < total; i++) {
        escreverPedido(arquivo, &pedidos[i]);
    }
    if (fclose(arquivo) != 0) {
        printf("ATENCAO: erro ao atualizar o arquivo.\n");
    }
}

/* Le o restante de uma linha. Retorna 1 se os dados estao corretos. */
int lerRestoDoPedido(FILE *arquivo, Pedido *pedido) {
    int i;

    for (i = 0; i < NUM_PRODUTOS; i++) {
        if (fscanf(arquivo, "%d", &pedido->quantidades[i]) != 1 ||
            pedido->quantidades[i] < 0 ||
            pedido->quantidades[i] > MAX_QUANTIDADE) {
            return 0;
        }
    }

    /* %49[^\n] le o nome com espacos, ate o fim da linha */
    if (fscanf(arquivo, " %49[^\n]", pedido->cliente) != 1) {
        return 0;
    }

    return pedido->status >= EM_PREPARO && pedido->status <= CANCELADO &&
           pedido->formaPagamento >= 1 &&
           pedido->formaPagamento <= NUM_PAGAMENTOS;
}

/*
 * Modo "r": carrega os pedidos salvos.
 * O fim da leitura e identificado pelo retorno do fscanf.
 * Retorna 0 se o arquivo estiver com problema.
 */
int carregarPedidos(Pedido pedidos[], int *total) {
    FILE *arquivo = fopen(ARQUIVO_PEDIDOS, "r");
    Pedido lido;
    int campos;
    int correto = 1;

    *total = 0;
    if (arquivo == NULL) {
        return 1; /* primeira execucao: o arquivo ainda nao existe */
    }

    campos = fscanf(arquivo, "%d %d %d %f", &lido.numero, &lido.status,
                    &lido.formaPagamento, &lido.total);
    while (campos == 4 && correto) {
        if (*total < MAX_PEDIDOS && lerRestoDoPedido(arquivo, &lido)) {
            pedidos[*total] = lido;
            (*total)++;
            campos = fscanf(arquivo, "%d %d %d %f", &lido.numero, &lido.status,
                            &lido.formaPagamento, &lido.total);
        } else {
            correto = 0;
        }
    }

    /* um arquivo correto termina com o fscanf retornando EOF */
    if (campos != EOF) {
        correto = 0;
    }

    fclose(arquivo);
    return correto;
}

/* ---------- Funcionalidades ---------- */

void mostrarCardapio(void) {
    int i;

    printf("\n--------------- CARDAPIO ---------------\n");
    for (i = 0; i < NUM_PRODUTOS; i++) {
        printf("%d  %-20s R$ %6.2f\n", cardapio[i].codigo, cardapio[i].nome,
               cardapio[i].preco);
    }
}

void mostrarPedido(const Pedido *pedido) {
    int i;

    printf("\nPedido %d - %s\n", pedido->numero, pedido->cliente);
    for (i = 0; i < NUM_PRODUTOS; i++) {
        if (pedido->quantidades[i] > 0) {
            printf("  %2d x %-20s R$ %7.2f\n", pedido->quantidades[i],
                   cardapio[i].nome,
                   pedido->quantidades[i] * cardapio[i].preco);
        }
    }
    printf("  Total: R$ %.2f | %s | %s\n", pedido->total,
           nomePagamento(pedido->formaPagamento), nomeStatus(pedido->status));
}

/* Preenche as quantidades. Retorna o numero de unidades escolhidas. */
int escolherItens(Pedido *pedido) {
    int codigo;
    int quantidade;
    int posicao;
    int unidades = 0;

    mostrarCardapio();
    do {
        codigo = lerInteiro("\nCodigo do produto (0 para terminar): ",
                            0, NUM_PRODUTOS);
        if (codigo != 0) {
            posicao = codigo - 1;

            if (pedido->quantidades[posicao] == MAX_QUANTIDADE) {
                printf("Limite de %d unidades por produto.\n", MAX_QUANTIDADE);
            } else {
                quantidade = lerInteiro("Quantidade: ", 1,
                        MAX_QUANTIDADE - pedido->quantidades[posicao]);
                pedido->quantidades[posicao] += quantidade;
                unidades += quantidade;
                printf("Adicionado: %d x %s. Total parcial: R$ %.2f\n",
                       quantidade, cardapio[posicao].nome,
                       calcularTotal(pedido));
            }
        }
    } while (codigo != 0);

    return unidades;
}

void novoPedido(Pedido pedidos[], int *total) {
    Pedido pedido = {0}; /* comeca com todos os campos zerados */

    if (*total == MAX_PEDIDOS) {
        printf("\nLimite de %d pedidos atingido.\n", MAX_PEDIDOS);
        return;
    }

    if (*total == 0) {
        pedido.numero = 1;
    } else {
        pedido.numero = pedidos[*total - 1].numero + 1;
    }

    printf("\n--- NOVO PEDIDO %d ---\n", pedido.numero);
    lerNome("Nome do cliente: ", pedido.cliente);

    if (escolherItens(&pedido) == 0) {
        printf("Nenhum item escolhido. Pedido descartado.\n");
        return;
    }

    pedido.formaPagamento = lerInteiro(
        "\nPagamento (1-Dinheiro, 2-Cartao, 3-Pix): ", 1, NUM_PAGAMENTOS);
    pedido.total = calcularTotal(&pedido);
    pedido.status = EM_PREPARO;

    mostrarPedido(&pedido);
    if (lerInteiro("\nConfirmar pedido? (1-Sim, 0-Nao): ", 0, 1) == 0) {
        printf("Pedido descartado.\n");
        return;
    }

    pedidos[*total] = pedido;
    (*total)++;
    acrescentarNoArquivo(&pedido);
    printf("Pedido %d registrado.\n", pedido.numero);
}

void listarPedidos(const Pedido pedidos[], int total) {
    int i;

    if (total == 0) {
        printf("\nNenhum pedido registrado.\n");
        return;
    }

    printf("\n%-4s %-25s %-12s %-10s\n", "No", "Cliente", "Status", "Total");
    for (i = 0; i < total; i++) {
        printf("%-4d %-25.25s %-12s R$ %7.2f\n", pedidos[i].numero,
               pedidos[i].cliente, nomeStatus(pedidos[i].status),
               pedidos[i].total);
    }
}

/* Retorna o endereco do pedido, ou NULL se ele nao existir. */
Pedido *encontrarPorNumero(Pedido pedidos[], int total, int numero) {
    int i;

    for (i = 0; i < total; i++) {
        if (pedidos[i].numero == numero) {
            return &pedidos[i];
        }
    }
    return NULL;
}

/* Busca por parte do nome, sem diferenciar maiusculas de minusculas. */
void buscarPorNome(const Pedido pedidos[], int total) {
    char procurado[TAM_NOME];
    char procuradoMinusculo[TAM_NOME];
    char clienteMinusculo[TAM_NOME];
    int encontrados = 0;
    int i;

    lerNome("Nome (ou parte do nome): ", procurado);
    paraMinusculas(procurado, procuradoMinusculo);

    for (i = 0; i < total; i++) {
        paraMinusculas(pedidos[i].cliente, clienteMinusculo);
        if (strstr(clienteMinusculo, procuradoMinusculo) != NULL) {
            mostrarPedido(&pedidos[i]);
            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("Nenhum pedido encontrado para \"%s\".\n", procurado);
    }
}

void buscarPedido(Pedido pedidos[], int total) {
    Pedido *pedido;
    int opcao;

    if (total == 0) {
        printf("\nNenhum pedido registrado.\n");
        return;
    }

    opcao = lerInteiro("\nBuscar por (1-Numero, 2-Nome, 0-Voltar): ", 0, 2);
    if (opcao == 1) {
        pedido = encontrarPorNumero(pedidos, total,
                    lerInteiro("Numero do pedido: ", 1, 999999));
        if (pedido == NULL) {
            printf("Pedido nao encontrado.\n");
        } else {
            mostrarPedido(pedido);
        }
    } else if (opcao == 2) {
        buscarPorNome(pedidos, total);
    }
}

void atualizarStatus(Pedido pedidos[], int total) {
    Pedido *pedido;
    int status;

    if (total == 0) {
        printf("\nNenhum pedido registrado.\n");
        return;
    }

    pedido = encontrarPorNumero(pedidos, total,
                lerInteiro("\nNumero do pedido: ", 1, 999999));
    if (pedido == NULL) {
        printf("Pedido nao encontrado.\n");
        return;
    }

    mostrarPedido(pedido);
    if (pedido->status == ENTREGUE || pedido->status == CANCELADO) {
        printf("Este pedido ja foi encerrado e nao pode ser alterado.\n");
        return;
    }

    status = lerInteiro("\nNovo status (1-Em preparo, 2-Pronto, 3-Entregue, "
                        "4-Cancelado, 0-Voltar): ", 0, CANCELADO);
    if (status != 0) {
        pedido->status = status;
        regravarArquivo(pedidos, total);
        printf("Pedido %d agora esta: %s.\n", pedido->numero,
               nomeStatus(status));
    }
}

void gerarRelatorio(const Pedido pedidos[], int total) {
    int vendas[NUM_PRODUTOS][NUM_PAGAMENTOS] = {0}; /* unidades vendidas */
    float faturado[NUM_PAGAMENTOS] = {0};
    float faturadoTotal = 0;
    int validos = 0;
    int maisVendido = 0;
    int maiorQuantidade = 0;
    int soma;
    int produto;
    int i;
    int j;

    for (i = 0; i < total; i++) {
        if (pedidos[i].status != CANCELADO) {
            j = pedidos[i].formaPagamento - 1;
            for (produto = 0; produto < NUM_PRODUTOS; produto++) {
                vendas[produto][j] += pedidos[i].quantidades[produto];
            }
            faturado[j] += pedidos[i].total;
            faturadoTotal += pedidos[i].total;
            validos++;
        }
    }

    if (validos == 0) {
        printf("\nAinda nao ha vendas para o relatorio.\n");
        return;
    }

    printf("\n------------- RELATORIO DE VENDAS -------------\n");
    printf("Unidades vendidas por forma de pagamento\n\n");
    printf("%-20s", "Produto");
    for (j = 0; j < NUM_PAGAMENTOS; j++) {
        printf("%9s", nomePagamento(j + 1));
    }
    printf("%7s\n", "Total");

    for (i = 0; i < NUM_PRODUTOS; i++) {
        soma = 0;
        printf("%-20s", cardapio[i].nome);
        for (j = 0; j < NUM_PAGAMENTOS; j++) {
            printf("%9d", vendas[i][j]);
            soma += vendas[i][j];
        }
        printf("%7d\n", soma);

        if (soma > maiorQuantidade) {
            maiorQuantidade = soma;
            maisVendido = i;
        }
    }

    printf("\nPedidos validos: %d (cancelados nao entram)\n", validos);
    for (j = 0; j < NUM_PAGAMENTOS; j++) {
        printf("Faturado em %-9s R$ %8.2f\n", nomePagamento(j + 1), faturado[j]);
    }
    printf("Faturamento total:    R$ %8.2f\n", faturadoTotal);
    printf("Produto mais vendido: %s (%d unidades)\n",
           cardapio[maisVendido].nome, maiorQuantidade);
}

/* ---------- Programa principal ---------- */

int main(void) {
    Pedido pedidos[MAX_PEDIDOS];
    int total;
    int opcao;

    if (!carregarPedidos(pedidos, &total)) {
        printf("O arquivo %s esta com problema.\n", ARQUIVO_PEDIDOS);
        printf("Corrija ou renomeie o arquivo e abra o programa de novo.\n");
        return 1;
    }

    do {
        printf("\n=========== LANCHONETE ===========\n");
        printf("1 - Ver cardapio\n");
        printf("2 - Novo pedido\n");
        printf("3 - Listar pedidos\n");
        printf("4 - Buscar pedido\n");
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
