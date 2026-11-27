
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct Cadastro {
    char nome[50];
    struct Cadastro *prox;
} Cadastro;

int main() {
    char fila[MAX][50];
    int inicio = 0, fim = 0;
    int quantidade = 0;

    char historico[MAX][50];
    int topo = -1;

    Cadastro *lista = NULL;

    int opcao;
    char nome[50];

    do {
        printf("\n=== SISTEMA DE ATENDIMENTO ===\n");
        printf("1 - Cadastrar pessoa\n");
        printf("2 - Chamar proximo\n");
        printf("3 - Mostrar fila\n");
        printf("4 - Mostrar cadastros\n");
        printf("5 - Historico de atendimento\n");
        printf("0 - Sair\n");
        printf("Escolha: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Opcao invalida!\n");
            while (getchar() != '\n');
            continue;
        }

        getchar();

        switch (opcao) {
            case 1: {
                if (quantidade == MAX) {
                    printf("Fila cheia!\n");
                    break;
                }

                printf("Nome da pessoa: ");
                fgets(nome, 50, stdin);
                nome[strcspn(nome, "\n")] = '\0';

                if (strlen(nome) == 0) {
                    printf("Nome invalido!\n");
                    break;
                }

                Cadastro *novo = malloc(sizeof(Cadastro));

                if (novo == NULL) {
                    printf("Erro de memoria!\n");
                    break;
                }

                strcpy(novo->nome, nome);
                novo->prox = lista;
                lista = novo;

                strcpy(fila[fim], nome);
                fim = (fim + 1) % MAX;
                quantidade++;

                printf("Cadastro realizado!\n");
                break;
            }

            case 2:
                if (quantidade == 0) {
                    printf("Nao existem pessoas na fila.\n");
                }
                else if (topo == MAX - 1) {
                    printf("Historico cheio!\n");
                    printf("Nao e possivel registrar outro atendimento.\n");
                }
                else {
                    topo++;
                    strcpy(historico[topo], fila[inicio]);

                    printf("Atendendo: %s\n", fila[inicio]);

                    inicio = (inicio + 1) % MAX;
                    quantidade--;
                }
                break;
            
            case 3:
                printf("\nPessoas aguardando:\n");

                if (quantidade == 0) {
                    printf("Fila vazia!\n");
                }

                for (int i = 0; i < quantidade; i++) {
                    int posicao = (inicio + i) % MAX;
                    printf("%s\n", fila[posicao]);
                }
                break;

            case 4: {
                printf("\nPessoas cadastradas:\n");

                Cadastro *atual = lista;

                if (atual == NULL) {
                    printf("Nenhum cadastro.\n");
                }

                while (atual != NULL) {
                    printf("%s\n", atual->nome);
                    atual = atual->prox;
                }
                break;
            }

            case 5:
                printf("\nHistorico de atendimentos:\n");

                if (topo == -1) {
                    printf("Nenhum atendimento realizado.\n");
                }

                for (int i = topo; i >= 0; i--) {
                    printf("%s\n", historico[i]);
                }
                break;

            case 0:
                printf("Encerrando o sistema...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 0);

    while (lista != NULL) {
        Cadastro *temp = lista;
        lista = lista->prox;
        free(temp);
    }

    return 0;
}
