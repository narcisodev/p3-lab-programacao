# Roteiro do vídeo

Duração prevista: cerca de 7 minutos (o permitido é de 5 a 10). São 5 slides, um para cada integrante. **Nenhum código aparece no vídeo.**

Antes de começar, troquem `[NOME 1]` a `[NOME 5]` pelos nomes de vocês.

| Parte | Quem | Assunto | Tempo |
|---|---|---|---|
| 1 | `[NOME 1]` | Apresentação e o problema | 1 min |
| 2 | `[NOME 2]` | A solução e o menu | 1 min 15 s |
| 3 | `[NOME 3]` | Demonstração: cardápio e pedidos | 2 min |
| 4 | `[NOME 4]` | Demonstração: lista, relatório e dados salvos | 1 min 45 s |
| 5 | `[NOME 5]` | Erros de digitação, limitações e encerramento | 1 min |

## Antes de gravar

- [ ] Compilar e fazer a demonstração inteira uma vez, para ver se o computador deixa o programa rodar.
- [ ] Apagar `pedidos.txt` e `relatorio.txt`, para começar sem pedidos.
- [ ] Aumentar a letra do terminal.
- [ ] Fechar o editor de código, para ele não aparecer na tela.
- [ ] Gravar a demonstração em um só computador. Se estiverem em lugares diferentes, uma pessoa compartilha a tela e digita enquanto cada um narra a sua parte.

---

## Parte 1: `[NOME 1]`

**Slide 1**
> **Sistema de Pedidos de Lanchonete**
> `[NOME 1]`, `[NOME 2]`, `[NOME 3]`, `[NOME 4]`, `[NOME 5]`
> Lab. de Programação
>
> O problema do pedido no papel:
> - O papel se perde na hora do movimento
> - A conta feita à mão pode sair errada
> - É difícil saber quanto foi vendido no dia

**Fala:**

"Olá, pessoal. Meu nome é `[NOME 1]` e, junto com `[NOME 2]`, `[NOME 3]`, `[NOME 4]` e `[NOME 5]`, vou apresentar o nosso trabalho: um sistema de pedidos para lanchonete.

A ideia veio de uma situação bem comum. Em muitas lanchonetes pequenas, o pedido é anotado em um papel. Na hora do movimento, esse papel pode se perder, a letra pode ficar difícil de entender e a conta, feita de cabeça, pode sair errada.

E quando o dia acaba, quem cuida da lanchonete quer responder perguntas simples: quanto foi vendido? Qual produto saiu mais? Com tudo no papel, é preciso somar pedido por pedido.

O nosso programa foi pensado para resolver esses três pontos: registrar o pedido, calcular o valor automaticamente e mostrar o resumo das vendas. Agora `[NOME 2]` vai explicar como ele funciona."

---

## Parte 2: `[NOME 2]`

**Slide 2**
> **A solução**
> - Programa em C, usado só pelo teclado
> - Cardápio com 4 produtos cadastrados
> - Menu numérico, fácil de aprender
> - Total calculado automaticamente
> - Pedidos salvos em arquivo
> - Relatório de vendas por produto
>
> Cada pedido guarda o nome do cliente, o produto, a quantidade e o valor total.
>
> Ao lado: Menu: 1 Ver cardápio, 2 Novo pedido, 3 Listar pedidos, 4 Relatório, 0 Sair

**Fala:**

"Valeu, `[NOME 1]`. Eu sou `[NOME 2]`.

O sistema é um programa escrito em linguagem C, que funciona no terminal. A pessoa do balcão usa só o teclado: escolhe um número no menu e responde às perguntas que aparecem na tela.

O cardápio já vem cadastrado com quatro produtos: X-Burguer a quinze reais, cachorro-quente a dez, batata frita a doze e refrigerante a seis.

O menu tem poucas opções, de propósito, para ser fácil de aprender. A opção 1 mostra o cardápio. A opção 2 registra um novo pedido. A opção 3 lista todos os pedidos feitos. A opção 4 mostra o relatório de vendas. E o zero encerra o programa.

Um ponto importante: cada pedido guarda o nome do cliente, o produto escolhido, a quantidade e o valor total. E essas informações não somem quando o programa é fechado, porque ficam salvas em um arquivo.

Agora `[NOME 3]` vai mostrar o programa funcionando."

---

## Parte 3: `[NOME 3]`

**Slide 3**
> **Novo pedido**
> 1. Nome do cliente
> 2. Código do produto
> 3. Quantidade
> 4. Total calculado e pedido salvo
>
> Cardápio: X-Burguer R$ 15, Cachorro-quente R$ 10, Batata frita R$ 12, Refrigerante R$ 6
> Exemplo: 2 X-Burguers = R$ 30
>
> Ao lado: O programa faz a conta e salva o pedido. Código ou quantidade inválidos: nada é registrado

Depois da primeira frase, saiam do slide e mostrem o terminal.

**Fala e ações:**

"Eu sou `[NOME 3]` e vou mostrar como registrar um pedido. São quatro passos: o nome, o produto, a quantidade e o total, que o programa calcula sozinho.

Esta é a tela inicial, com o menu. Primeiro vou digitar 1, para ver o cardápio."

*Digitar `1`.*

"Aqui aparecem os quatro produtos, cada um com seu código e preço. Esse código é o que usamos na hora de fazer o pedido.

Agora vamos atender a primeira pessoa. Digito 2, de novo pedido."

*Digitar `2`, depois `Ana`.*

"O programa pede o nome do cliente. Vou colocar Ana. Em seguida, ele mostra o cardápio outra vez, para não precisar decorar os códigos. Ana quer dois X-Burguers, então digito o código 1 e a quantidade 2."

*Digitar `1`, depois `2`.*

"Pronto: o pedido foi registrado e o total, trinta reais, foi calculado automaticamente.

Vou registrar mais um. Carlos quer uma porção de batata frita."

*Digitar `2`, `Carlos`, `3`, `1`.*

"Doze reais. E se a Ana também quiser dois refrigerantes? Cada pedido tem um produto, então registramos um novo pedido no nome dela."

*Digitar `2`, `Ana`, `4`, `2`.*

"Mais doze reais. Agora temos três pedidos, e `[NOME 4]` vai mostrar como consultá-los."

---

## Parte 4: `[NOME 4]`

**Slide 4**
> **Consultas**
> - Lista: cliente, quantidade, produto e valor de cada pedido
> - Relatório: unidades e valor por produto
> - Faturamento total
> - Relatório salvo em arquivo de texto
>
> Exemplo do dia: X-Burguer 2 = R$ 30, Batata 1 = R$ 12, Refri 2 = R$ 12. Total: R$ 54
>
> Ao lado: Os pedidos continuam salvos ao fechar o programa. É só abrir de novo e consultar

Depois da primeira frase, voltem para o terminal.

**Fala e ações:**

"Eu sou `[NOME 4]`. Depois de registrar os pedidos, dá para consultar tudo de duas formas: pela lista e pelo relatório.

Primeiro a lista. Digito 3."

*Digitar `3`.*

"Aqui estão os três pedidos, numerados na ordem em que foram feitos, com o nome do cliente, a quantidade, o produto e o valor de cada um.

Agora o relatório, na opção 4."

*Digitar `4`.*

"Em vez de olhar pedido por pedido, o relatório junta as vendas por produto. Vendemos dois X-Burguers, somando trinta reais, nenhum cachorro-quente, uma batata frita, de doze reais, e dois refrigerantes, também doze. O faturamento total é de cinquenta e quatro reais.

Esse relatório também é salvo em um arquivo de texto, que pode ser aberto ou impresso depois."

*Abrir o `relatorio.txt` no Bloco de Notas e fechar em seguida.*

"Falta mostrar que os pedidos não se perdem. Vou sair do programa e abrir de novo."

*Digitar `0`, executar o programa outra vez e digitar `3`.*

"Como vocês podem ver, os três pedidos continuam lá. Agora `[NOME 5]` vai finalizar a apresentação."

---

## Parte 5: `[NOME 5]`

**Slide 5**
> **Próximos passos**
> O que já resolve: registra pedidos, calcula valores e mostra o total vendido.
> Hoje: um produto por pedido, cardápio fixo, até 50 pedidos e sem editar ou cancelar.
> Depois: vários itens no mesmo pedido, editar e cancelar, cadastrar produtos pelo programa.
>
> Ao lado: Agradecemos a atenção!

Comecem no terminal e depois mostrem o slide.

**Fala e ações:**

"Eu sou `[NOME 5]`. Antes de encerrar, quero mostrar o que acontece quando alguém erra a digitação. Vou fazer um pedido com um código que não existe."

*Digitar `2`, `Bia`, `9`, `1`.*

"O programa avisa que o código é inválido e não registra o pedido. O mesmo vale para uma quantidade menor que um ou para uma opção que não está no menu."

*Mostrar o slide 5.*

"Como é uma primeira versão, o sistema tem limitações. Cada pedido tem apenas um produto, o cardápio é fixo, cabem até cinquenta pedidos e ainda não dá para editar ou cancelar um pedido.

Esses são justamente os próximos passos: permitir vários itens no mesmo pedido, editar e cancelar, e cadastrar produtos novos pelo próprio programa.

Mesmo simples, o sistema já resolve o problema que apresentamos: registra os pedidos, calcula os valores e mostra quanto foi vendido.

Esse foi o nosso trabalho. Em nome do grupo, agradecemos a atenção!"
