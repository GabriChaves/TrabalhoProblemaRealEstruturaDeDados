#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100       /* capacidade da fila de espera */
#define TAM_NOME 50

typedef struct {
    char dados[MAX][TAM_NOME];
    int inicio;      
    int fim;         
    int quantidade;
} Fila;

void filaInicializar(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->quantidade = 0;
}

int filaVazia(const Fila *f) { return f->quantidade == 0; }
int filaCheia(const Fila *f) { return f->quantidade == MAX; }

int enqueue(Fila *f, const char *nome) {
    if (filaCheia(f)) return 0;
    strcpy(f->dados[f->fim], nome);
    f->fim = (f->fim + 1) % MAX;
    f->quantidade++;
    return 1;
}

int dequeue(Fila *f, char *nome) {
    if (filaVazia(f)) return 0;
    strcpy(nome, f->dados[f->inicio]);
    f->inicio = (f->inicio + 1) % MAX;
    f->quantidade--;
    return 1;
}

void filaMostrar(const Fila *f) {
    printf("\nPessoas aguardando (%d):\n", f->quantidade);
    if (filaVazia(f)) {
        printf("Fila vazia!\n");
        return;
    }
    for (int i = 0; i < f->quantidade; i++) {
        printf("%d. %s\n", i + 1, f->dados[(f->inicio + i) % MAX]);
    }
}

typedef struct Cadastro {
    char nome[TAM_NOME];
    struct Cadastro *prox;
} Cadastro;

int listaInserirInicio(Cadastro **lista, const char *nome) {
    Cadastro *novo = malloc(sizeof(Cadastro));
    if (novo == NULL) return 0;
    strcpy(novo->nome, nome);
    novo->prox = *lista;
    *lista = novo;
    return 1;
}

Cadastro *listaBuscar(Cadastro *lista, const char *nome, int *comparacoes) {
    *comparacoes = 0;
    for (Cadastro *atual = lista; atual != NULL; atual = atual->prox) {
        (*comparacoes)++;
        if (strcmp(atual->nome, nome) == 0) return atual;
    }
    return NULL;
}

void listaMostrar(const Cadastro *lista) {
    printf("\nPessoas cadastradas (mais recente primeiro):\n");
    if (lista == NULL) {
        printf("Nenhum cadastro.\n");
        return;
    }
    for (const Cadastro *atual = lista; atual != NULL; atual = atual->prox) {
        printf("%s\n", atual->nome);
    }
}

void listaLiberar(Cadastro **lista) {
    while (*lista != NULL) {
        Cadastro *temp = *lista;
        *lista = (*lista)->prox;
        free(temp);
    }
}

typedef struct NoPilha {
    char nome[TAM_NOME];
    struct NoPilha *prox;
} NoPilha;

typedef struct {
    NoPilha *topo;
    int tamanho;
} Pilha;

void pilhaInicializar(Pilha *p) {
    p->topo = NULL;
    p->tamanho = 0;
}

int push(Pilha *p, const char *nome) {
    NoPilha *novo = malloc(sizeof(NoPilha));
    if (novo == NULL) return 0;
    strcpy(novo->nome, nome);
    novo->prox = p->topo;
    p->topo = novo;
    p->tamanho++;
    return 1;
}

int pop(Pilha *p, char *nome) {
    if (p->topo == NULL) return 0;
    NoPilha *temp = p->topo;
    strcpy(nome, temp->nome);
    p->topo = temp->prox;
    free(temp);
    p->tamanho--;
    return 1;
}

void pilhaMostrar(const Pilha *p) {
    printf("\nHistorico de atendimentos (mais recente primeiro):\n");
    if (p->topo == NULL) {
        printf("Nenhum atendimento realizado.\n");
        return;
    }
    int i = 1;
    for (const NoPilha *atual = p->topo; atual != NULL; atual = atual->prox) {
        printf("%d. %s\n", i++, atual->nome);
    }
}

void pilhaLiberar(Pilha *p) {
    char descarte[TAM_NOME];
    while (pop(p, descarte)) { }
}

void compararEstruturas(const Fila *f) {
    int n = f->quantidade;
    if (n == 0) {
        printf("\nFila vazia! Cadastre algumas pessoas primeiro.\n");
        return;
    }

    char nomes[MAX][TAM_NOME];
    for (int i = 0; i < n; i++) {
        strcpy(nomes[i], f->dados[(f->inicio + i) % MAX]);
    }

    printf("\n--- Ordem de CHEGADA ---\n");
    for (int i = 0; i < n; i++) printf("%d. %s\n", i + 1, nomes[i]);

    printf("\n--- Se usassemos FILA (FIFO) ---\n");
    for (int i = 0; i < n; i++) printf("%d. %s\n", i + 1, nomes[i]);
    printf("Ordem justa. 1 operacao por atendimento (dequeue O(1)).\n");

    printf("\n--- Se usassemos PILHA (LIFO) ---\n");
    for (int i = n - 1; i >= 0; i--) printf("%d. %s\n", n - i, nomes[i]);
    printf("Ordem INVERTIDA: quem chegou por ultimo seria atendido primeiro.\n");
    
    printf("\n--- Se usassemos LISTA ENCADEADA (insere no inicio) ---\n");
    Cadastro *tmp = NULL;
    for (int i = 0; i < n; i++) {
        if (!listaInserirInicio(&tmp, nomes[i])) {
            printf("Erro de memoria!\n");
            listaLiberar(&tmp);
            return;
        }
    }
    int passos = 0, posicao = 0;
    while (tmp != NULL) {
        Cadastro *anterior = NULL, *atual = tmp;
        while (atual->prox != NULL) {
            anterior = atual;
            atual = atual->prox;
            passos++;
        }
        printf("%d. %s\n", ++posicao, atual->nome);
        if (anterior == NULL) tmp = NULL;
        else anterior->prox = NULL;
        free(atual);
    }
    printf("Ordem correta, mas foram %d nos percorridos so para remover (O(n) por atendimento).\n",
           passos);

    printf("\nConclusao: so a FILA entrega a ordem correta com custo O(1) na remocao.\n");
}

int lerTexto(char *destino, int tamanho) {
    if (fgets(destino, tamanho, stdin) == NULL) {
        destino[0] = '\0';
        return 0;
    }
    size_t len = strlen(destino);
    if (len > 0 && destino[len - 1] == '\n') {
        destino[len - 1] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
    return 1;
}

int lerOpcao(void) {
    char linha[20];
    int opcao;
    if (!lerTexto(linha, sizeof(linha))) return 0;  /* EOF encerra o programa */
    if (sscanf(linha, "%d", &opcao) != 1) return -1;
    return opcao;
}

int main(void) {
    Fila fila;
    Pilha historico;
    Cadastro *cadastros = NULL;

    filaInicializar(&fila);
    pilhaInicializar(&historico);

    int opcao;
    char nome[TAM_NOME];

    do {
        printf("\n=== SISTEMA DE ATENDIMENTO ===\n");
        printf("1 - Cadastrar pessoa\n");
        printf("2 - Chamar proximo\n");
        printf("3 - Mostrar fila de espera\n");
        printf("4 - Mostrar cadastros\n");
        printf("5 - Historico de atendimentos\n");
        printf("6 - Buscar pessoa cadastrada\n");
        printf("7 - Comparar Fila x Pilha x Lista (demonstracao)\n");
        printf("0 - Sair\n");
        printf("Escolha: ");

        opcao = lerOpcao();

        switch (opcao) {

            case 1:
                if (filaCheia(&fila)) {
                    printf("Fila cheia!\n");
                    break;
                }
                printf("Nome da pessoa: ");
                lerTexto(nome, TAM_NOME);
                if (strlen(nome) == 0) {
                    printf("Nome invalido!\n");
                    break;
                }
                if (!listaInserirInicio(&cadastros, nome)) {   
                    printf("Erro de memoria!\n");
                    break;
                }
                enqueue(&fila, nome);                           
                printf("Cadastro realizado!\n");
                break;

            case 2:
                if (filaVazia(&fila)) {
                    printf("Nao existem pessoas na fila.\n");
                    break;
                }
                dequeue(&fila, nome);                           
                if (!push(&historico, nome)) {                  
                    printf("Erro de memoria ao registrar historico!\n");
                }
                printf("Atendendo: %s\n", nome);
                break;

            case 3:
                filaMostrar(&fila);
                break;

            case 4:
                listaMostrar(cadastros);
                break;

            case 5:
                pilhaMostrar(&historico);
                break;

            case 6: {
                printf("Nome para buscar: ");
                lerTexto(nome, TAM_NOME);
                int comparacoes;
                Cadastro *achado = listaBuscar(cadastros, nome, &comparacoes);
                if (achado != NULL) {
                    printf("'%s' esta cadastrado (%d comparacoes).\n",
                           achado->nome, comparacoes);
                } else {
                    printf("'%s' nao encontrado (%d comparacoes).\n",
                           nome, comparacoes);
                }
                break;
            }

            case 7:
                compararEstruturas(&fila);
                break;

            case 0:
                printf("Encerrando o sistema...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 0);

    listaLiberar(&cadastros);
    pilhaLiberar(&historico);

    return 0;
}
