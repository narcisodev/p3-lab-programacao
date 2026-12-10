# Roadmap

O contexto do trabalho e as decisões estão no [README](../README.md). Marque os itens conforme forem concluídos.

## Etapas

### 0. Preparação
- [x] Definir o tema (pedidos de lanchonete)
- [x] Documentar o contexto e o plano
- [x] Instalar e testar o compilador C
- [ ] Definir os integrantes e a data de entrega

### 1. Base do programa
- [x] Structs `Produto` e `Pedido`, com `typedef`
- [x] Cardápio pré-cadastrado
- [x] Menu principal com laço e `switch`
- [x] Função de leitura de números

### 2. Pedidos
- [x] Ver cardápio
- [x] Novo pedido e cálculo do total
- [x] Listar pedidos
- [x] Salvar e carregar os pedidos em arquivo

### 3. Relatório
- [x] Matriz com unidades e valor por produto
- [x] Faturamento total
- [x] Salvar o relatório em arquivo

### 4. Testes e revisão
- [ ] Testar entradas inválidas (letra no lugar de número, código inexistente, quantidade negativa)
- [ ] Testar limites (nenhum pedido, lista de pedidos cheia, nome muito longo)
- [ ] Testar arquivo inexistente e arquivo com pedidos salvos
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
Produto: nome, preco
Pedido:  cliente, produto, quantidade, total

Produto cardapio[4]
Pedido  pedidos[50]
float   resumo[4][2]   // por produto: unidades e valor
```

## Onde cada conceito aparece

| Conceito | Uso no programa |
|---|---|
| Variáveis e operadores | Quantidade, total do pedido, faturamento |
| `if` / `else if` | Validação do novo pedido |
| `switch case` | Menu principal |
| Laços de repetição | Menu, listagens, relatório, leitura do arquivo |
| Vetores | Cardápio e pedidos |
| Strings | Nome do cliente e dos produtos |
| Matrizes | Resumo do relatório |
| Structs | `Produto` e `Pedido`, com `typedef` |
| Ponteiros | `calcularTotal`, `salvarPedido` e `novoPedido` |
| Funções | Uma por opção do menu, mais as de apoio |
| Arquivos | `pedidos.txt` (`r`, `a`) e `relatorio.txt` (`w`), com `fprintf`, `fscanf` e `fclose` |
| Pseudocódigo e fluxograma | Seções abaixo |

## Fluxograma

```mermaid
flowchart TD
    A([Início]) --> B[Carregar pedidos do arquivo]
    B --> C[Mostrar menu]
    C --> D[/Ler opção/]
    D --> E{Opção válida?}
    E -- Não --> F[Avisar erro] --> C
    E -- Sim --> G{Sair?}
    G -- Sim --> H([Fim])
    G -- Não --> I[Executar a funcionalidade escolhida]
    I --> J{Novo pedido ou relatório?}
    J -- Sim --> K[Salvar no arquivo] --> C
    J -- Não --> C
```

## Pseudocódigo

```
INICIO
    carregar os pedidos do arquivo
    REPITA
        mostrar o menu
        ler opcao
        ESCOLHA opcao
            CASO 1: mostrar cardapio
            CASO 2: criar pedido e salvar no arquivo
            CASO 3: listar pedidos
            CASO 4: mostrar o relatorio e salvar no arquivo
            CASO 0: encerrar
            OUTRO:  avisar opcao invalida
        FIM_ESCOLHA
    ATE opcao = 0
FIM
```

## Plano do vídeo

Sem mostrar código. Duração alvo: 5 a 6 minutos (o mínimo é 5, então cronometrem no ensaio).

| Slide | Conteúdo | Tempo |
|---|---|---|
| 1 | Título, integrantes e o problema da lanchonete | 1 min |
| 2 | A ideia da aplicação e para quem serve | 1 min |
| 3 | Funcionalidades | 1 min |
| 4 | Fluxo de um pedido, seguido da demonstração do programa rodando | 2 a 3 min |
| 5 | Limitações, próximos passos e encerramento | 30 s |
