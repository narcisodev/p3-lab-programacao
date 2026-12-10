# Como o código funciona

Guia de estudo do [lanchonete.c](../lanchonete.c), para todos do grupo conseguirem explicar o programa. Leia com o código aberto ao lado.

## Visão geral

1. Ao abrir, o programa carrega os pedidos salvos em `pedidos.txt`.
2. Mostra o menu e espera uma opção.
3. Executa a função daquela opção e volta ao menu, até a pessoa escolher sair.
4. Sempre que um pedido é criado ou muda de status, o arquivo é atualizado.

## Os dados

**Structs** juntam informações que pertencem à mesma coisa:

- `struct produto`: código, nome e preço.
- `struct pedido`: número, nome do cliente, quantidades, forma de pagamento, total e status.

**Vetores:**

- `cardapio`: os 8 produtos.
- `pedidos`: até 50 pedidos, declarado dentro da `main`.
- `quantidades`, dentro de cada pedido: a posição 0 guarda quantos X-Burguer, a posição 1 quantas X-Salada, e assim por diante. Por isso o código usa `codigo - 1`, já que o vetor começa em 0 e o cardápio começa em 1.

**Textos:** `nomesStatus` e `nomesPagamento` guardam os nomes. O status vai de 1 (em preparo) a 4 (cancelado), por isso o código usa `nomesStatus[status - 1]`.

A variável `total`, na `main`, conta quantos pedidos existem. Ela também indica a próxima posição livre do vetor. Como nenhum pedido é apagado, o pedido número `n` está sempre na posição `n - 1`.

## Ponteiros: o que saber explicar

| No código | Significado |
|---|---|
| `&p` | O endereço da variável `p` |
| `struct pedido *p` | Uma variável que guarda o endereço de um pedido |
| `p->total` | O campo `total` do pedido apontado (com a variável direta seria `p.total`) |
| `int *total` | A função recebe o endereço do contador para poder alterá-lo |
| `*total = *total + 1` | Soma 1 no contador original, o da `main` |

Sem ponteiro, a função receberia uma **cópia** do valor e a alteração se perderia quando ela terminasse. Vetores são diferentes: ao passar `pedidos` para uma função, o que vai é o endereço do primeiro elemento, então ela altera o vetor original.

## Função por função

### Leitura do teclado

| Função | O que faz |
|---|---|
| `limparBuffer` | Descarta o que sobrou na linha digitada, inclusive o Enter |
| `lerInteiro` | Repete a pergunta até receber um número dentro do intervalo. Se a pessoa digitar letras, o `scanf` não altera `valor`, que continua fora do intervalo |
| `lerNome` | Lê o nome com espaços, usando `" %49[^\n]"` (até 49 letras, até o Enter) |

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
| `carregarPedidos` | Abre com `"r"`, lê linha por linha e devolve quantos pedidos leu |

**Como a leitura sabe quando parar:** o `fscanf` retorna quantos valores conseguiu ler. Enquanto retornar 4 (os quatro primeiros campos da linha), há mais um pedido.

**Se o `fopen` retornar `NULL`:** na leitura, o programa entende que é a primeira execução e começa sem pedidos. Na gravação, avisa que houve erro.

### Funcionalidades

| Função | O que faz |
|---|---|
| `mostrarCardapio` | Lista os produtos com um `for` |
| `calcularTotal` | Percorre os 8 produtos somando quantidade × preço |
| `mostrarPedido` | Mostra um pedido, só com os itens de quantidade maior que zero |
| `novoPedido` | Pede nome, itens e pagamento, mostra o resumo e só grava se for confirmado. `struct pedido p = {0}` começa tudo zerado |
| `listarPedidos` | Mostra uma tabela com todos os pedidos |
| `buscarPedido` | Compara o nome digitado com o de cada pedido usando `strcmp`, que retorna 0 quando são iguais |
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
Em `novoPedido` (o contador), em `calcularTotal`, `mostrarPedido`, `escreverPedido` e `acrescentarNoArquivo` (o pedido) e no `FILE *` dos arquivos.

## Limitações

Servem para o último slide do vídeo.

- O cardápio é fixo no código.
- Cabem no máximo 50 pedidos, e não há como apagar os antigos pelo programa.
- A busca por cliente só encontra o nome escrito exatamente igual, inclusive maiúsculas.
- Não há data nem hora, então o relatório soma tudo o que está salvo.
- O programa não confere se o `pedidos.txt` foi alterado à mão.
- Mudar preços ou a ordem do cardápio afeta como os pedidos já salvos são exibidos.
