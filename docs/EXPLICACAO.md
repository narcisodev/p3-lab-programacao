# Como o código funciona

Guia de estudo do [lanchonete.c](../lanchonete.c), para todos do grupo conseguirem explicar o programa. Leia com o código aberto ao lado.

## Visão geral

1. Ao abrir, o programa carrega os pedidos salvos em `pedidos.txt`.
2. Mostra o menu e espera uma opção.
3. Executa a função daquela opção e volta ao menu, até a pessoa escolher sair.

## Os dados

**Structs** juntam informações que pertencem à mesma coisa:

- `Produto`: nome e preço.
- `Pedido`: nome do cliente, código do produto, quantidade e total.

O `typedef` dá um nome ao tipo, então basta escrever `Pedido p`.

**Vetores:**

- `cardapio`: os 4 produtos.
- `pedidos`: até 50 pedidos, declarado dentro da `main`.

O código do produto vai de 1 a 4, mas o vetor começa em 0. Por isso o programa usa `cardapio[p.produto - 1]`.

A variável `total`, na `main`, conta quantos pedidos existem. Ela também indica a próxima posição livre do vetor.

**Strings:** `nome` e `cliente` são vetores de caracteres com 30 posições, ou seja, até 29 letras.

## Ponteiros: o que saber explicar

| No código | Significado |
|---|---|
| `&p` | O endereço da variável `p` |
| `Pedido *p` | Uma variável que guarda o endereço de um pedido |
| `p->total` | O campo `total` do pedido apontado (com a variável direta seria `p.total`) |
| `int *total` | A função recebe o endereço do contador para poder alterá-lo |
| `*total = *total + 1` | Soma 1 no contador original, o da `main` |

Sem ponteiro, a função receberia uma **cópia** do valor e a alteração se perderia quando ela terminasse. Vetores são diferentes: ao passar `pedidos` para uma função, o que vai é o endereço do primeiro elemento, então ela altera o vetor original.

## Função por função

| Função | O que faz |
|---|---|
| `limparBuffer` | Descarta o que sobrou na linha digitada, inclusive o Enter |
| `lerNumero` | Lê um número. Se a pessoa digitar letras, devolve -1, que é inválido em todo o programa |
| `mostrarCardapio` | Lista os produtos com um `for` |
| `calcularTotal` | Multiplica a quantidade pelo preço e guarda no pedido, usando ponteiro |
| `salvarPedido` | Abre o arquivo com `"a"` e grava o pedido no final |
| `carregarPedidos` | Abre com `"r"`, lê linha por linha e devolve quantos pedidos leu |
| `novoPedido` | Pede os dados e, com `if` / `else if`, registra ou recusa o pedido |
| `listarPedidos` | Mostra todos os pedidos |
| `mostrarRelatorio` | Monta a matriz de resumo, soma o faturamento e mostra na tela. Com `"w"`, grava o mesmo em `relatorio.txt` |
| `main` | Carrega os pedidos e repete o menu com `do while` e `switch` |

## O arquivo

Cada pedido ocupa uma linha:

```
1 2 30.00 Maria da Silva
```

Na ordem: produto 1 (X-Burguer), quantidade 2, total 30,00 e o nome. O nome fica por último porque pode ter espaços, e o `%29[^\n]` lê até o fim da linha.

**Como a leitura sabe quando parar:** o `fscanf` retorna quantos valores conseguiu ler. Enquanto retornar 4, há mais um pedido. Quando o arquivo acaba, o retorno é diferente de 4 e o `while` termina.

## A matriz do relatório

`resumo[4][2]` tem uma **linha para cada produto** e duas colunas: unidades vendidas e valor vendido.

|  | Unidades `[0]` | Valor `[1]` |
|---|---|---|
| X-Burguer `[0]` | 2 | 30,00 |
| Cachorro-quente `[1]` | 0 | 0,00 |

A função percorre os pedidos e soma cada um na linha do seu produto.

## Perguntas que o professor pode fazer

**Por que não usar `feof`?**
O `feof` só fica verdadeiro depois que uma leitura já falhou. Um laço com `while (!feof(...))` costuma processar o último registro duas vezes. Testar o retorno do `fscanf` evita isso.

**Qual a diferença entre `"r"`, `"w"` e `"a"`?**
O `"r"` só lê. O `"w"` apaga o conteúdo antes de gravar. O `"a"` mantém o que existe e escreve no final.

**Por que o relatório usa `"w"` e os pedidos usam `"a"`?**
O relatório é refeito por inteiro, então o antigo pode ser apagado. Os pedidos precisam ser mantidos, e o novo entra no final.

**Para que serve o `fclose`?**
Fecha o arquivo e garante que o que foi escrito seja realmente gravado no disco.

**Onde há ponteiros?**
Em `calcularTotal` e `salvarPedido` (o pedido), em `novoPedido` (o contador) e no `FILE *` dos arquivos.

## Limitações

Servem para o último slide do vídeo.

- Cada pedido tem um único produto.
- O cardápio é fixo no código.
- Cabem no máximo 50 pedidos, e não há como apagá-los pelo programa.
- Não dá para editar ou cancelar um pedido.
- O programa não confere se o `pedidos.txt` foi alterado à mão.
