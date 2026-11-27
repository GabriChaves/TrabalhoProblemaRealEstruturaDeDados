# Trabalho - Problema Real: Estruturas de Dados

📌 **Objetivo:**
-
- Escolher uma situação real do cotidiano em que as Estruturas de Dados sejam importantes para resolver um problema.
- Desenvolver um sistema simples na linguagem C, demonstrando como essas estruturas funcionam na prática.

# 🏥 Sistema de Fila de Atendimento

-
Imagine uma clínica ou hospital onde várias pessoas precisam aguardar atendimento. Sem uma organização adequada, podem acontecer confusões, como pessoas sendo atendidas fora da ordem de chegada.

Para resolver esse problema, foi desenvolvido um sistema de fila de atendimento utilizando a linguagem C.

O programa permite cadastrar pessoas, chamar a próxima para atendimento, visualizar quem está aguardando e consultar o histórico de atendimentos.

O sistema utiliza três Estruturas de Dados: Fila, Lista Encadeada e Pilha.

## 1️⃣ - Fila (Queue)
-
A Fila é a principal estrutura utilizada no sistema, pois organiza as pessoas pela ordem de chegada.

Ela funciona no formato FIFO (First In, First Out), ou seja, o primeiro que entra é o primeiro que sai.

Quando uma pessoa é cadastrada, ela é adicionada ao final da fila através da operação de inserção (enqueue). Quando chega sua vez, ela é removida do início da fila (dequeue).

**Vantagem:** mantém a ordem correta de atendimento e é simples de implementar.

**Limitação:** na implementação utilizada, a fila possui capacidade limitada de 100 pessoas.

**Impacto:** evita confusões e organiza o atendimento de maneira justa.

## 2️⃣ - Lista Encadeada (Linked List)
-
A Lista Encadeada é utilizada para armazenar os nomes de todas as pessoas cadastradas no sistema.

Diferente de um vetor comum, ela utiliza nós conectados por ponteiros. Cada nó guarda o nome de uma pessoa e o endereço do próximo elemento.

No programa, cada novo cadastro é inserido no início da lista, permitindo adicionar novos registros sem precisar deslocar os elementos anteriores.

**Vantagem:** permite aumentar a quantidade de cadastros dinamicamente, utilizando memória conforme a necessidade.

**Limitação:** exige o uso de ponteiros e gerenciamento de memória.

**Impacto:** facilita o armazenamento e a organização dos cadastros.

## 3️⃣ - Pilha (Stack)
-
A Pilha é utilizada para armazenar o histórico das pessoas que já foram atendidas.

Ela funciona no formato LIFO (Last In, First Out), ou seja, o último que entra é o primeiro que sai.

Sempre que uma pessoa é atendida, seu nome é armazenado no topo da pilha através da operação PUSH.

Caso seja necessário consultar os últimos atendimentos, o sistema apresenta primeiro o registro mais recente.

**Vantagem:** permite acessar rapidamente o último atendimento registrado.

**Limitação:** segue uma ordem específica, dificultando o acesso direto a registros antigos.

**Impacto:** facilita a consulta do histórico de atendimentos.

## 📊 Comparação das Estruturas de Dados

As três estruturas possuem características diferentes. A comparação considera o custo das operações e a facilidade de utilização em nosso sistema.

| Critério | Fila | Lista Encadeada | Pilha |
|---|---|---|---|
| Inserção | O(1) | O(1) | O(1) |
| Remoção | O(1) | O(n)* | O(1) |
| Busca | O(n) | O(n) | O(n) |
| Organização | FIFO | Sequencial | LIFO |
| Acesso | Início e final | Percurso dos nós | Topo |
| Implementação | Fácil | Média | Fácil |
| Memória | Fixa | Dinâmica | Fixa |

*Na lista encadeada, considera-se a remoção de um elemento por busca. A remoção do primeiro nó custa O(1).

### Análise comparativa

- **Fila:** apresenta bom desempenho para inserção e remoção, sendo ideal para organizar pessoas pela ordem de chegada.
- **Lista Encadeada:** permite adicionar cadastros dinamicamente, sem precisar definir um limite fixo de elementos.
- **Pilha:** permite registrar e consultar rapidamente os últimos atendimentos realizados.

Cada estrutura possui uma finalidade diferente, mas todas contribuem para o funcionamento do sistema.

## ⭐ Qual é a melhor Estrutura de Dados?
-
A Fila é a estrutura mais adequada para o problema apresentado, pois o objetivo principal do sistema é organizar os atendimentos respeitando a ordem de chegada.

Seu funcionamento FIFO garante que a primeira pessoa cadastrada seja a primeira a ser atendida.

As outras estruturas complementam o funcionamento do programa, mas a fila é a principal responsável por solucionar o problema.

## 💻 Implementação em C
-
O sistema foi desenvolvido utilizando a linguagem C e possui um menu interativo com as seguintes opções:

1. Cadastrar pessoa.
2. Chamar próximo atendimento.
3. Mostrar fila de espera.
4. Mostrar pessoas cadastradas.
5. Consultar histórico de atendimentos.
6. Encerrar o programa.

A implementação demonstra na prática como diferentes Estruturas de Dados podem trabalhar juntas para resolver um problema real.

## 📝 Conclusão
-
Com esse projeto, foi possível entender como as Estruturas de Dados são utilizadas em situações do cotidiano.

A Fila organiza a ordem de atendimento, a Lista Encadeada armazena os cadastros e a Pilha mantém o histórico dos atendimentos.

Dessa forma, o sistema demonstra como a programação pode ajudar a resolver problemas simples do dia a dia, tornando os processos mais organizados e eficientes.
