# Sistema de Pedidos de Lanchonete

Aplicação de console em C para registrar e acompanhar pedidos de uma lanchonete. Trabalho da disciplina de Laboratório de Programação.

**Situação atual (10/12/2026):** programa em [lanchonete.c](lanchonete.c), simplificado e compilando sem avisos. Faltam os testes dessa versão, a revisão pelo grupo e o vídeo. O andamento está em [docs/ROADMAP.md](docs/ROADMAP.md), e o guia para o grupo estudar o código está em [docs/EXPLICACAO.md](docs/EXPLICACAO.md).

## Enunciado do trabalho

> Criar uma aplicação em C utilizando todos os conceitos vistos em sala de aula.
>
> Gravar um vídeo (YouTube), tempo de 5 a 10 min, explicando a ideia da aplicação, o que ela faz e como as funcionalidades são utilizadas (não mostrar código, apenas a abstração do programa). Máximo de 5 slides.
>
> A atividade pode ser desenvolvida em grupos de até 5 pessoas.

**Entregas:**

- [ ] Arquivo do código (`.c`)
- [ ] Link do vídeo no YouTube

## Conceitos vistos em aula

O programa deve usar todos eles:

- Pensamento computacional, ambiente de desenvolvimento, introdução à linguagem C, pseudocódigo e fluxograma
- Variáveis, operadores e condicionais (`if`, `else if`, `switch case`)
- Laços de repetição
- Vetores e operações com vetores
- Strings (vetores de caracteres)
- Matrizes
- Structs
- Ponteiros e funções
- Arquivos: `fopen`, `fclose`, modos `r`, `w` e `a`, `fprintf` e `fscanf`. Orientação do professor: controlar a leitura pelo retorno do `fscanf`, não por `feof`

A disciplina também teve uma avaliação prática em duplas (pair programming).

## O que o programa faz

| Opção do menu | Função |
|---|---|
| Ver cardápio | Lista os produtos com código e preço |
| Novo pedido | Registra o nome do cliente, os itens, as quantidades e a forma de pagamento |
| Listar pedidos | Mostra todos os pedidos com total e status |
| Buscar pedido | Procura pelo nome do cliente, escrito exatamente igual |
| Atualizar status | Em preparo, pronto, entregue ou cancelado |
| Relatório de vendas | Total faturado, produto mais vendido e vendas por forma de pagamento |
| Sair | Encerra o programa |

## Decisões do projeto

- **Um único arquivo:** `lanchonete.c`, na raiz do repositório (a confirmar com o professor).
- **Foco no que foi visto em aula:** sem alocação dinâmica (`malloc`), listas encadeadas ou recursão.
- **Textos sem acento no programa:** evita caracteres quebrados no console do Windows.
- **Cardápio fixo no código:** não há tela para cadastrar produtos.
- **Limite de 50 pedidos** no total e 99 unidades por vez ao adicionar um item.
- **Pedido entregue ou cancelado não muda mais** de status.

## Onde os pedidos ficam salvos

No arquivo `pedidos.txt`, criado na pasta de onde o programa é executado. Cada linha é um pedido:

```
numero status pagamento total qtd1 qtd2 ... qtd8 nome do cliente
```

| Momento | Modo do `fopen` |
|---|---|
| Ao abrir o programa | `r`, para carregar os pedidos |
| Ao registrar um pedido | `a`, para acrescentar uma linha |
| Ao mudar um status | `w`, para regravar tudo |

O programa não confere o conteúdo do arquivo, então não o edite à mão. Para começar do zero, apague o `pedidos.txt`.

## Como compilar e executar

Com o GCC instalado, na pasta do projeto (PowerShell):

```powershell
gcc lanchonete.c -o lanchonete -Wall -Wextra
.\lanchonete.exe
```

O computador usado no projeto tem o GCC 16.2.0 (MinGW-w64), instalado em 09/12/2026. Em outro computador com Windows, é possível instalar o mesmo pacote com:

```powershell
winget install --id BrechtSanders.WinLibs.POSIX.UCRT --exact
```

Depois de instalar, feche e abra o editor ou o terminal para o comando `gcc` ser reconhecido.

## Pontos em aberto

- Integrantes do grupo (até 5)
- Data de entrega
- Confirmar se a entrega é mesmo um único arquivo `.c`
