#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM_FILA 5  // Tamanho máximo da fila de peças

// Estrutura que representa uma peça de Tetris
typedef struct {
    char nome;  // Tipo da peça ('I', 'O', 'T', 'L')
    int id;     // Identificador único
} Peca;

// Estrutura da fila circular
typedef struct {
    Peca pecas[TAM_FILA];
    int inicio;
    int fim;
    int tamanho;
} Fila;

// ---------- PROTÓTIPOS DAS FUNÇÕES ----------
void inicializarFila(Fila *f);
int filaVazia(Fila *f);
int filaCheia(Fila *f);
void enfileirar(Fila *f, Peca nova);
Peca desenfileirar(Fila *f);
void exibirFila(Fila *f);
Peca gerarPeca();

// ---------- FUNÇÃO PRINCIPAL ----------
int main() {
    Fila fila;
    inicializarFila(&fila);

    srand(time(NULL)); // Semente para geração aleatória

    // Inicializa a fila com 5 peças
    for (int i = 0; i < TAM_FILA; i++) {
        enfileirar(&fila, gerarPeca());
    }

    int opcao;
    do {
        printf("\n=============================\n");
        printf("      Fila de peças Tetris\n");
        printf("=============================\n");
        exibirFila(&fila);
        printf("\nOpções:\n");
        printf("1 - Jogar peça (dequeue)\n");
        printf("2 - Inserir nova peça (enqueue)\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                if (!filaVazia(&fila)) {
                    Peca jogada = desenfileirar(&fila);
                    printf("\n>> Peça jogada: [%c %d]\n", jogada.nome, jogada.id);
                } else {
                    printf("\n>> Fila vazia! Nenhuma peça para jogar.\n");
                }
                break;

            case 2:
                if (!filaCheia(&fila)) {
                    Peca nova = gerarPeca();
                    enfileirar(&fila, nova);
                    printf("\n>> Nova peça gerada e adicionada: [%c %d]\n", nova.nome, nova.id);
                } else {
                    printf("\n>> Fila cheia! Não é possível adicionar nova peça.\n");
                }
                break;

            case 0:
                printf("\nEncerrando o programa...\n");
                break;

            default:
                printf("\n>> Opção inválida!\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}

// ---------- FUNÇÕES AUXILIARES ----------

// Inicializa a fila vazia
void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->fim = -1;
    f->tamanho = 0;
}

// Verifica se a fila está vazia
int filaVazia(Fila *f) {
    return f->tamanho == 0;
}

// Verifica se a fila está cheia
int filaCheia(Fila *f) {
    return f->tamanho == TAM_FILA;
}

// Insere uma nova peça no final da fila
void enfileirar(Fila *f, Peca nova) {
    if (filaCheia(f)) {
        printf("Erro: fila cheia.\n");
        return;
    }
    f->fim = (f->fim + 1) % TAM_FILA;
    f->pecas[f->fim] = nova;
    f->tamanho++;
}

// Remove a peça da frente da fila
Peca desenfileirar(Fila *f) {
    Peca removida = f->pecas[f->inicio];
    f->inicio = (f->inicio + 1) % TAM_FILA;
    f->tamanho--;
    return removida;
}

// Exibe o conteúdo atual da fila
void exibirFila(Fila *f) {
    if (filaVazia(f)) {
        printf("\nFila de peças: [vazia]\n");
        return;
    }
    printf("\nFila de peças:\n");
    for (int i = 0; i < f->tamanho; i++) {
        int idx = (f->inicio + i) % TAM_FILA;
        printf("[%c %d] ", f->pecas[idx].nome, f->pecas[idx].id);
    }
    printf("\n");
}

// Gera automaticamente uma nova peça com tipo e ID únicos
Peca gerarPeca() {
    static int proximoID = 0;  // contador global de IDs
    char tipos[] = {'I', 'O', 'T', 'L'};
    Peca nova;
    nova.nome = tipos[rand() % 4];
    nova.id = proximoID++;
    return nova;
}
