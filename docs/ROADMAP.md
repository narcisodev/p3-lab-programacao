# Roadmap

O contexto do trabalho e as decisões estão no [README](../README.md). Marque os itens conforme forem concluídos.

## Etapas

### 0. Preparação
- [x] Definir o tema (pedidos de lanchonete)
- [x] Documentar o contexto e o plano
- [x] Instalar e testar o compilador C
- [ ] Definir os integrantes e a data de entrega

### 1. Base do programa
- [x] Constantes, structs `Produto` e `Pedido`
- [x] Cardápio pré-cadastrado
- [x] Menu principal com laço e `switch`
- [x] Funções de leitura com validação de entrada

### 2. Pedidos
- [x] Ver cardápio
- [x] Novo pedido, com vários itens e cálculo do total
- [x] Listar pedidos
- [x] Buscar por número e por nome do cliente
- [x] Atualizar status e cancelar
- [x] Salvar e carregar os pedidos em arquivo

### 3. Relatório
- [x] Matriz de vendas (produto x forma de pagamento), ignorando cancelados
- [x] Total faturado e produto mais vendido

### 4. Testes e revisão
- [x] Testar entradas inválidas (letra no lugar de número, código inexistente, quantidade negativa)
- [x] Testar limites (nenhum pedido, lista de pedidos cheia, nome muito longo)
- [x] Testar arquivo inexistente e arquivo com problema
- [x] Compilar sem avisos com `-Wall -Wextra`
- [x] Conferir a tabela de conceitos abaixo
- [ ] Todos do grupo testarem o programa e entenderem o código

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
int     vendas[NUM_PRODUTOS][NUM_PAGAMENTOS]   // unidades, calculada no relatório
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
| Arquivos | `pedidos.txt` com `fopen` (`r`, `a`, `w`), `fprintf`, `fscanf` e `fclose` |
| Pseudocódigo e fluxograma | Seções abaixo |

## Fluxograma

```mermaid
flowchart TD
    A([Início]) --> B[Carregar pedidos do arquivo]
    B --> V{Arquivo com problema?}
    V -- Sim --> W[Avisar] --> H
    V -- Não --> C[Mostrar menu]
    C --> D[/Ler opção/]
    D --> E{Opção válida?}
    E -- Não --> F[Avisar erro] --> C
    E -- Sim --> G{Sair?}
    G -- Sim --> H([Fim])
    G -- Não --> I[Executar a funcionalidade escolhida]
    I --> J{Pedido criado ou alterado?}
    J -- Sim --> K[Salvar no arquivo] --> C
    J -- Não --> C
```

## Pseudocódigo

```
INICIO
    carregar os pedidos do arquivo
    SE o arquivo estiver com problema ENTAO
        avisar e encerrar
    FIM_SE
    REPITA
        mostrar o menu
        ler opcao
        ESCOLHA opcao
            CASO 1: mostrar cardapio
            CASO 2: criar pedido e salvar no arquivo
            CASO 3: listar pedidos
            CASO 4: buscar pedido
            CASO 5: atualizar status e salvar no arquivo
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
