# Roadmap

O contexto do trabalho e as decisões estão no [README](../README.md). Marque os itens conforme forem concluídos.

## Etapas

### 0. Preparação
- [x] Definir o tema (pedidos de lanchonete)
- [x] Documentar o contexto e o plano
- [ ] Instalar e testar o compilador C
- [ ] Definir os integrantes e a data de entrega

### 1. Base do programa
- [ ] Constantes, structs `Produto` e `Pedido`
- [ ] Cardápio pré-cadastrado
- [ ] Menu principal com laço e `switch`
- [ ] Funções de leitura com validação de entrada

### 2. Pedidos
- [ ] Ver cardápio
- [ ] Novo pedido, com vários itens e cálculo do total
- [ ] Listar pedidos
- [ ] Buscar por número e por nome do cliente
- [ ] Atualizar status e cancelar

### 3. Relatório
- [ ] Matriz de vendas (produto x forma de pagamento), ignorando cancelados
- [ ] Total faturado e produto mais vendido

### 4. Testes e revisão
- [ ] Testar entradas inválidas (letra no lugar de número, código inexistente, quantidade negativa)
- [ ] Testar limites (nenhum pedido, lista de pedidos cheia, nome muito longo)
- [ ] Compilar sem avisos com `-Wall -Wextra`
- [ ] Conferir a tabela de conceitos abaixo
- [ ] Todos do grupo entenderem o código

### 5. Vídeo e entrega
- [ ] Montar os slides (máximo 5)
- [ ] Ensaiar e gravar (5 a 10 min)
- [ ] Publicar no YouTube e testar o link em uma janela anônima
- [ ] Enviar o arquivo `.c` e o link

## Estrutura dos dados

```
Produto: codigo, nome, preco
Pedido:  numero, cliente, quantidades[NUM_PRODUTOS], formaPagamento, total, status

Produto cardapio[NUM_PRODUTOS]
Pedido  pedidos[MAX_PEDIDOS]
float   vendas[NUM_PRODUTOS][NUM_PAGAMENTOS]   // calculada ao gerar o relatório
```

## Onde cada conceito aparece

| Conceito | Uso no programa |
|---|---|
| Variáveis e operadores | Quantidades, subtotais, total do pedido |
| `if` / `else if` | Validação de entradas, busca, status |
| `switch case` | Menu principal, forma de pagamento, status |
| Laços de repetição | Menu, inclusão de itens, listagens |
| Vetores | Cardápio, pedidos, quantidades por produto |
| Strings | Nome do cliente e dos produtos, busca por nome |
| Matrizes | Vendas por produto e forma de pagamento |
| Structs | `Produto` e `Pedido` |
| Ponteiros | Funções que alteram o pedido e o contador de pedidos |
| Funções | Uma por opção do menu, mais as de leitura |
| Pseudocódigo e fluxograma | Seções abaixo |

## Fluxograma

```mermaid
flowchart TD
    A([Início]) --> B[Carregar cardápio]
    B --> C[Mostrar menu]
    C --> D[/Ler opção/]
    D --> E{Opção válida?}
    E -- Não --> F[Avisar erro] --> C
    E -- Sim --> G{Sair?}
    G -- Sim --> H([Fim])
    G -- Não --> I[Executar a funcionalidade escolhida] --> C
```

## Pseudocódigo

```
INICIO
    carregar o cardapio
    totalPedidos <- 0
    REPITA
        mostrar o menu
        ler opcao
        ESCOLHA opcao
            CASO 1: mostrar cardapio
            CASO 2: criar pedido
            CASO 3: listar pedidos
            CASO 4: buscar pedido
            CASO 5: atualizar status
            CASO 6: gerar relatorio
            CASO 0: encerrar
            OUTRO:  avisar opcao invalida
        FIM_ESCOLHA
    ATE opcao = 0
FIM
```

## Plano do vídeo

Sem mostrar código. Duração alvo: 7 a 8 minutos.

| Slide | Conteúdo | Tempo |
|---|---|---|
| 1 | Título, integrantes e o problema da lanchonete | 1 min |
| 2 | A ideia da aplicação e para quem serve | 1 min |
| 3 | Funcionalidades | 1 min 30 s |
| 4 | Fluxo de um pedido, seguido da demonstração do programa rodando | 3 a 4 min |
| 5 | Limitações, próximos passos e encerramento | 30 s |
