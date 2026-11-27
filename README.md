# Trabalho - Problema Real: Estruturas de Dados

📌 **Objetivo:**
- Escolher uma situação real do cotidiano em que as Estruturas de Dados sejam importantes para resolver um problema.
- Desenvolver um sistema simples na linguagem C, demonstrando como essas estruturas funcionam na prática.
- Responder à pergunta central do trabalho: *dado um problema real, qual Estrutura de Dados é mais adequada para resolvê-lo e por quê?*

# 🏥 Sistema de Fila de Atendimento

Imagine uma clínica ou hospital onde várias pessoas precisam aguardar atendimento. Sem uma organização adequada, podem acontecer confusões, como pessoas sendo atendidas fora da ordem de chegada.

Para resolver esse problema, foi desenvolvido um sistema de fila de atendimento utilizando a linguagem C.

O programa permite cadastrar pessoas, chamar a próxima para atendimento, visualizar quem está aguardando, consultar o histórico de atendimentos e buscar pessoas cadastradas.

O sistema utiliza três Estruturas de Dados: **Fila**, **Lista Encadeada** e **Pilha**.

## 🎯 O que o sistema precisa resolver

1. **Atender na ordem de chegada** (necessidade principal);
2. **Manter o cadastro** de todas as pessoas e permitir consultá-lo;
3. **Registrar o histórico** dos atendimentos, com o mais recente em evidência.

| Necessidade | Estrutura de Dados | Funções no código |
|---|---|---|
| Ordem de atendimento | Fila | `enqueue()`, `dequeue()` |
| Cadastro de pessoas | Lista Encadeada | `listaInserirInicio()`, `listaBuscar()` |
| Histórico de atendimentos | Pilha | `push()`, `pop()` |

---

## 1️⃣ - Fila (Queue)

A Fila é a principal estrutura utilizada no sistema, pois organiza as pessoas pela ordem de chegada.

Ela funciona no formato FIFO (First In, First Out), ou seja, o primeiro que entra é o primeiro que sai. Foi implementada como um vetor circular de 100 posições.

Quando uma pessoa é cadastrada, ela é adicionada ao final da fila através da operação de inserção (`enqueue`). Quando chega sua vez, ela é removida do início da fila (`dequeue`).

**Operações:** `enqueue`, `dequeue`, `filaVazia`, `filaCheia`, `filaMostrar`.

**Vantagem:** mantém a ordem correta de atendimento, com inserção e remoção em O(1), e é simples de implementar.

**Limitação:** na implementação utilizada, a fila possui capacidade limitada de 100 pessoas aguardando ao mesmo tempo. A busca por nome é O(n).

**Impacto:** evita confusões e organiza o atendimento de maneira justa. É a estrutura que resolve o problema central.

## 2️⃣ - Lista Encadeada (Linked List)

A Lista Encadeada é utilizada para armazenar os nomes de todas as pessoas cadastradas no sistema.

Diferente de um vetor comum, ela utiliza nós conectados por ponteiros. Cada nó guarda o nome de uma pessoa e o endereço do próximo elemento.

No programa, cada novo cadastro é inserido no início da lista, permitindo adicionar novos registros sem precisar deslocar os elementos anteriores. Também é possível buscar uma pessoa pelo nome (opção 6 do menu).

**Operações:** inserir no início (`listaInserirInicio`), percorrer (`listaMostrar`), buscar (`listaBuscar`) e liberar a memória (`listaLiberar`).

**Vantagem:** permite aumentar a quantidade de cadastros dinamicamente, utilizando memória conforme a necessidade, com inserção em O(1).

**Limitação:** exige o uso de ponteiros e gerenciamento de memória. A busca é O(n) e não existe acesso direto por posição.

**Impacto:** permite consultar quem está cadastrado mesmo depois de a pessoa já ter saído da fila, sem limite fixo de cadastros.

## 3️⃣ - Pilha (Stack)

A Pilha é utilizada para armazenar o histórico das pessoas que já foram atendidas.

Ela funciona no formato LIFO (Last In, First Out), ou seja, o último que entra é o primeiro que sai. Foi implementada com nós encadeados, então não tem limite de tamanho.

Sempre que uma pessoa é atendida, seu nome é armazenado no topo da pilha através da operação PUSH. Ao consultar o histórico, o sistema apresenta primeiro o registro mais recente.

**Operações:** `push`, `pop`, `pilhaMostrar`, `pilhaLiberar`.

**Vantagem:** permite acessar rapidamente o último atendimento registrado, com push e pop em O(1).

**Limitação:** só o topo é acessível diretamente, o que dificulta o acesso a registros antigos.

**Impacto:** o histórico é exibido do atendimento mais recente para o mais antigo, sem nenhum trabalho extra.

---

## 📊 Comparação das Estruturas de Dados

A comparação considera o papel de cada estrutura **no problema real**: controlar a ordem de atendimento.

| Critério | Fila | Lista Encadeada | Pilha |
|---|---|---|---|
| Facilidade de implementação | Fácil | Média | Fácil |
| Organização | FIFO | Sequencial | LIFO |
| Inserção | O(1) no final | O(1) no início | O(1) no topo |
| Remoção | O(1) no início | O(1) no início, **O(n)** no último nó* | O(1) no topo |
| Busca | O(n) | O(n) | O(n) |
| Acesso | Início e final | Percurso dos nós | Topo |
| Desempenho | Constante nas operações principais | Ruim para remover o mais antigo | Constante nas operações principais |
| Memória | Fixa (100 posições) | Dinâmica | Dinâmica |
| Adequação a "atender por ordem de chegada" | ✅ Total | ⚠️ Parcial (custo O(n)) | ❌ Inadequada (inverte a ordem) |

*Com ponteiro apenas para o início, o nó mais antigo é o último da lista, e achá-lo exige percorrer tudo. Com ponteiro para o final, a lista se tornaria, na prática, uma fila.

### Análise comparativa

- **Fila:** apresenta bom desempenho para inserção e remoção e respeita a ordem de chegada, sendo ideal para organizar o atendimento.
- **Lista Encadeada:** permite adicionar cadastros dinamicamente, mas remover o mais antigo exige percorrer a lista inteira.
- **Pilha:** registra e consulta rapidamente os últimos atendimentos, mas inverte a ordem, o que não serve para organizar quem será chamado.

### 🧪 Teste prático (opção 7 do menu)

A opção 7 pega as pessoas que estão aguardando e mostra, com código real, a ordem de atendimento que cada estrutura produziria. Exemplo com Ana, Bruno e Carla (nessa ordem de chegada):

| Estrutura | Ordem de atendimento | Observação |
|---|---|---|
| Fila | Ana, Bruno, Carla | ✅ Correta, 1 operação por atendimento |
| Pilha | Carla, Bruno, Ana | ❌ Invertida, o que é injusto |
| Lista Encadeada | Ana, Bruno, Carla | ⚠️ Correta, mas com nós percorridos só para remover |

---

## ⭐ Qual é a melhor Estrutura de Dados?

A **Fila** é a estrutura mais adequada para o problema apresentado, pois a regra que define o problema é: *quem chegou primeiro deve ser atendido primeiro*. Essa regra é exatamente o comportamento FIFO.

- **Contra a Pilha:** ela segue LIFO, então a última pessoa a chegar seria a primeira atendida. Isso viola a regra central do problema, mesmo com push e pop em O(1). Velocidade não compensa uma ordem errada.
- **Contra a Lista Encadeada:** ela até produz a ordem correta, mas, como os cadastros entram no início, a pessoa mais antiga fica no último nó. Atendê-la exige percorrer a lista toda, O(n) a cada atendimento. Corrigir isso com um ponteiro para o final transformaria a lista em uma fila, ou seja, a própria necessidade do problema leva à Fila.
- **A favor da Fila:** insere no final e remove no início, ambos em O(1), sem percorrer nada, e a ordem de chegada é garantida pela própria estrutura.

A limitação de 100 posições é aceitável: representa as pessoas aguardando ao mesmo tempo (quem é atendido sai da fila e libera espaço), e o sistema avisa "Fila cheia!" quando o limite é atingido.

As outras estruturas complementam o sistema, cada uma em uma necessidade diferente, mas a fila é a principal responsável por solucionar o problema.

---

## 💻 Implementação em C

O sistema possui um menu interativo com as seguintes opções:

| Opção | Ação | Estrutura em uso |
|---|---|---|
| 1 | Cadastrar pessoa | Lista + Fila (`enqueue`) |
| 2 | Chamar próximo atendimento | Fila (`dequeue`) + Pilha (`push`) |
| 3 | Mostrar fila de espera | Fila |
| 4 | Mostrar pessoas cadastradas | Lista |
| 5 | Consultar histórico de atendimentos | Pilha |
| 6 | Buscar pessoa cadastrada | Lista (`listaBuscar`) |
| 7 | Comparar Fila x Pilha x Lista | As três |
| 0 | Encerrar o programa | - |

### ▶️ Como compilar e executar

```bash
gcc main.c -o atendimento
./atendimento
```

### 📁 Arquivos do repositório

```
├── main.c                                                           # código-fonte do sistema
├── README.md                                                        # situação-problema, comparação e justificativa
└── EstruturaDeDados-TrabalhoProblemaReal-FilaDeAtendimento.pdf      # apresentação do trabalho
```

A implementação demonstra na prática como diferentes Estruturas de Dados podem trabalhar juntas para resolver um problema real.

## 📝 Conclusão

Com esse projeto, foi possível entender que a escolha da Estrutura de Dados deve partir das características do problema.

A Fila organiza a ordem de atendimento, a Lista Encadeada armazena os cadastros e a Pilha mantém o histórico dos atendimentos. Entre as três, a Fila é a que resolve o problema principal, pois a regra "primeiro a chegar, primeiro a ser atendido" é exatamente o funcionamento FIFO.

Dessa forma, o sistema demonstra como a programação pode ajudar a resolver problemas simples do dia a dia, tornando os processos mais organizados e eficientes.
