# Sistema de Pedidos de Lanchonete

Aplicação de console em C para registrar e acompanhar pedidos de uma lanchonete. Trabalho da disciplina de Laboratório de Programação.

**Situação atual (09/12/2026):** planejamento feito, código ainda não iniciado. O andamento está em [docs/ROADMAP.md](docs/ROADMAP.md).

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

A disciplina também teve uma avaliação prática em duplas (pair programming).

## O que o programa faz

| Opção do menu | Função |
|---|---|
| Ver cardápio | Lista os produtos com código e preço |
| Novo pedido | Registra o nome do cliente, os itens, as quantidades e a forma de pagamento |
| Listar pedidos | Mostra todos os pedidos com total e status |
| Buscar pedido | Procura por número ou por nome do cliente |
| Atualizar status | Em preparo, pronto, entregue ou cancelado |
| Relatório de vendas | Total faturado, produto mais vendido e vendas por forma de pagamento |
| Sair | Encerra o programa |

## Decisões do projeto

- **Um único arquivo:** `lanchonete.c`, na raiz do repositório (a confirmar com o professor).
- **Somente o que foi visto em aula:** sem arquivos em disco, alocação dinâmica (`malloc`), listas encadeadas ou recursão.
- **Dados só em memória:** os pedidos são perdidos ao fechar o programa, porque gravação em arquivo não está na lista de conteúdos.
- **Textos sem acento no programa:** evita caracteres quebrados no console do Windows.
- **Cardápio fixo no código:** não há tela para cadastrar produtos.

## Como compilar e executar

Com o GCC instalado, na pasta do projeto (PowerShell):

```powershell
gcc lanchonete.c -o lanchonete -Wall -Wextra
.\lanchonete.exe
```

Em 09/12/2026 nenhum compilador C foi encontrado no PATH do computador usado no projeto. É preciso instalar um (por exemplo, o MinGW-w64) ou usar uma IDE que já traga o compilador, como o Code::Blocks.

## Pontos em aberto

- Integrantes do grupo (até 5)
- Data de entrega
- Confirmar se a entrega é mesmo um único arquivo `.c`
