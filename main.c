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
        scanf("%d", &opcao);
        getchar();
        switch (opcao) {
            case 1: {
                if (fim == MAX) {
                    printf("Fila cheia!\n");
                    break;
                }
                printf("Nome da pessoa: ");
                fgets(nome, 50, stdin);
                nome[strcspn(nome, "\n")] = '\0';
                strcpy(fila[fim], nome);
                fim++;
                Cadastro *novo = malloc(sizeof(Cadastro));
                if (novo == NULL) {
                    printf("Erro de memoria!\n");
                    fim--;
                    break;
                }
                strcpy(novo->nome, nome);
                novo->prox = lista;
                lista = novo;
                printf("Cadastro realizado!\n");
                break;
            }
            case 2:
                if (inicio == fim) {
                    printf("Nao existem pessoas na fila.\n");
                } else {
                    strcpy(historico[++topo], fila[inicio]);
                    printf("Atendendo: %s\n", fila[inicio]);
                    inicio++;
                }
                break;
            case 3:
                printf("\nPessoas aguardando:\n");
                if (inicio == fim) {
                    printf("Fila vazia!\n");
                }
                for (int i = inicio; i < fim; i++) {
                    printf("%s\n", fila[i]);
                }
                break;
            case 4:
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
