# Como o código funciona

Guia de estudo do [lanchonete.c](../lanchonete.c), para todos do grupo conseguirem explicar o programa. Leia com o código aberto ao lado.

## Visão geral

1. Ao abrir, o programa carrega os pedidos salvos em `pedidos.txt`.
2. Mostra o menu e espera uma opção.
3. Executa a função daquela opção e volta ao menu, até a pessoa escolher sair.
4. Sempre que um pedido é criado ou muda de status, o arquivo é atualizado.

O código está dividido, de cima para baixo, em: constantes e structs, leitura do teclado, textos e cálculos, arquivo, funcionalidades e `main`.

## Os dados

**Constantes (`#define`)** dão nome a números fixos. `MAX_PEDIDOS` é mais claro que um `50` solto, e para mudar o limite basta alterar uma linha.

**Structs** juntam informações que pertencem à mesma coisa:

- `Produto`: código, nome e preço.
- `Pedido`: número, nome do cliente, quantidades, forma de pagamento, total e status.

**Vetores:**

- `cardapio`: os 8 produtos. É `const` porque não muda.
- `pedidos`: até 50 pedidos, declarado dentro da `main`.
- `quantidades`, dentro de cada pedido: a posição 0 guarda quantos X-Burguer, a posição 1 quantas X-Salada, e assim por diante. Por isso o código usa `codigo - 1`, já que o vetor começa em 0 e o cardápio começa em 1.

A variável `total`, na `main`, conta quantos pedidos existem. Ela também indica a próxima posição livre do vetor.

## Ponteiros: o que saber explicar

| No código | Significado |
|---|---|
| `&pedido` | O endereço da variável `pedido` |
| `Pedido *pedido` | Uma variável que guarda o endereço de um pedido |
| `pedido->total` | O campo `total` do pedido apontado (com a variável direta seria `pedido.total`) |
| `int *total` | A função recebe o endereço do contador para poder alterá-lo |
| `(*total)++` | Soma 1 no contador original, o da `main` |
| `NULL` | Ponteiro que não aponta para nada, usado para "não encontrado" |

Sem ponteiro, a função receberia uma **cópia** do valor e a alteração se perderia quando ela terminasse. Vetores são diferentes: ao passar `pedidos` para uma função, o que vai é o endereço do primeiro elemento, então ela altera o vetor original.

## Função por função

### Leitura do teclado

| Função | O que faz |
|---|---|
| `lerTexto` | Lê uma linha com `fgets`, tira o Enter do final e descarta o que passar do tamanho. Se a entrada for encerrada, sai do programa |
| `lerInteiro` | Repete a pergunta até receber um número dentro do intervalo. O `sscanf` com `"%d %c"` só retorna 1 quando há um número e mais nada |
| `lerNome` | Pula os espaços do começo e não aceita nome vazio |

### Textos e cálculos

| Função | O que faz |
|---|---|
| `nomeStatus` e `nomePagamento` | Transformam um número em texto com `switch` |
| `calcularTotal` | Percorre os 8 produtos somando quantidade × preço |
| `paraMinusculas` | Copia um texto letra por letra, em minúsculas, para a busca |

### Arquivo

Cada pedido ocupa uma linha:

```
1 2 3 63.00 3 0 0 0 0 3 0 0 Maria da Silva
```

Na ordem: número 1, status 2 (pronto), pagamento 3 (Pix), total 63,00, as 8 quantidades (3 X-Burguer e 3 refrigerantes) e o nome. O nome fica por último porque pode ter espaços.

| Função | O que faz |
|---|---|
| `escreverPedido` | Grava uma linha com `fprintf` |
| `acrescentarNoArquivo` | Abre com `"a"` e grava só o pedido novo no final |
| `regravarArquivo` | Abre com `"w"`, que apaga o conteúdo, e grava todos de novo |
| `lerRestoDoPedido` | Lê as quantidades e o nome e confere se os valores fazem sentido |
| `carregarPedidos` | Abre com `"r"` e lê linha por linha |

**Como a leitura sabe quando parar:** o `fscanf` retorna quantos valores conseguiu ler. Enquanto retornar 4 (os quatro primeiros campos da linha), há mais um pedido. No fim do arquivo ele retorna `EOF`. Qualquer outro resultado significa que o arquivo está errado, e o programa encerra sem alterá-lo, para não apagar dados.

**Se o `fopen` retornar `NULL`:** na leitura, o programa entende que é a primeira execução e começa sem pedidos. Na gravação, avisa que não conseguiu salvar.

### Funcionalidades

| Função | O que faz |
|---|---|
| `mostrarCardapio` | Lista os produtos com um `for` |
| `mostrarPedido` | Mostra um pedido, só com os itens de quantidade maior que zero |
| `escolherItens` | Repete com `do while` até o código 0. Escolher o mesmo produto de novo soma a quantidade |
| `novoPedido` | Pede nome, itens e pagamento, mostra o resumo e só grava se for confirmado. `Pedido pedido = {0}` começa tudo zerado |
| `listarPedidos` | Mostra uma tabela com todos os pedidos |
| `encontrarPorNumero` | Devolve o **endereço** do pedido, ou `NULL` |
| `buscarPorNome` | Usa `strstr` para achar parte do nome, sem diferenciar maiúsculas |
| `buscarPedido` | Pergunta se a busca é por número ou por nome |
| `atualizarStatus` | Muda o status e regrava o arquivo. Pedido entregue ou cancelado não muda mais |
| `gerarRelatorio` | Monta a matriz de vendas e calcula o faturamento |

### A matriz do relatório

`vendas[8][3]` tem uma **linha para cada produto** e uma **coluna para cada forma de pagamento**:

|  | Dinheiro `[0]` | Cartão `[1]` | Pix `[2]` |
|---|---|---|---|
| X-Burguer `[0]` | 0 | 0 | 3 |
| X-Salada `[1]` | 0 | 0 | 0 |

A função percorre os pedidos, ignora os cancelados e soma cada quantidade na célula certa. Depois soma cada linha para achar o produto mais vendido (em caso de empate, vale o primeiro do cardápio). A matriz é montada na hora, então um cancelamento já aparece no próximo relatório.

### `main`

Carrega os pedidos e repete o menu em um `do while`, com um `switch` que chama a função de cada opção. O `do while` é usado porque o menu precisa aparecer pelo menos uma vez.

## Perguntas que o professor pode fazer

**Por que não usar `feof`?**
O `feof` só fica verdadeiro depois que uma leitura já falhou. Um laço com `while (!feof(...))` costuma processar o último registro duas vezes. Testar o retorno do `fscanf` evita isso.

**Qual a diferença entre `"w"` e `"a"`?**
O `"w"` apaga o conteúdo antes de gravar. O `"a"` mantém o que existe e escreve no final. Os dois criam o arquivo se ele não existir.

**Para que serve o `fclose`?**
Fecha o arquivo e garante que o que foi escrito seja realmente gravado no disco.

**Os pedidos se perdem ao fechar o programa?**
Não. Eles ficam em `pedidos.txt` e são carregados na próxima execução.

**Onde há ponteiros?**
Em `novoPedido` (o contador), `calcularTotal` e `mostrarPedido` (o pedido), `encontrarPorNumero` (o retorno) e no `FILE *` dos arquivos.

## Limitações

Servem para o último slide do vídeo.

- O cardápio é fixo no código.
- Cabem no máximo 50 pedidos, e não há como apagar os antigos pelo programa.
- Não há data nem hora, então o relatório soma tudo o que está salvo.
- Mudar preços ou a ordem do cardápio afeta como os pedidos já salvos são exibidos.
