#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM_FILA 5   // Número fixo de peças na fila
#define TAM_PILHA 3  // Capacidade máxima da pilha de reserva

// -------------------- Estrutura de dados --------------------
typedef struct {
    char nome;  // Tipo da peça ('I', 'O', 'T', 'L')
    int id;     // Identificador único da peça
} Peca;

// Estrutura da fila circular
typedef struct {
    Peca pecas[TAM_FILA];
    int inicio;
    int fim;
    int tamanho;
} Fila;

// Estrutura da pilha
typedef struct {
    Peca pecas[TAM_PILHA];
    int topo;
} Pilha;

// -------------------- Protótipos --------------------
void inicializarFila(Fila *f);
void inicializarPilha(Pilha *p);
int filaVazia(Fila *f);
int filaCheia(Fila *f);
int pilhaVazia(Pilha *p);
int pilhaCheia(Pilha *p);
void enfileirar(Fila *f, Peca nova);
Peca desenfileirar(Fila *f);
void empilhar(Pilha *p, Peca nova);
Peca desempilhar(Pilha *p);
void exibirEstado(Fila *f, Pilha *p);
Peca gerarPeca();

// -------------------- Função principal --------------------
int main() {
    Fila fila;
    Pilha pilha;
    int opcao;
    srand(time(NULL));

    inicializarFila(&fila);
    inicializarPilha(&pilha);

    // Inicializa a fila com 5 peças
    for (int i = 0; i < TAM_FILA; i++) {
        enfileirar(&fila, gerarPeca());
    }

    do {
        printf("\n=========================================\n");
        printf("       ESTADO ATUAL DAS PEÇAS\n");
        printf("=========================================\n");
        exibirEstado(&fila, &pilha);

        printf("\nOpções:\n");
        printf("1 - Jogar peça\n");
        printf("2 - Reservar peça\n");
        printf("3 - Usar peça reservada\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: { // Jogar peça
                if (!filaVazia(&fila)) {
                    Peca jogada = desenfileirar(&fila);
                    printf("\n>> Peça jogada: [%c %d]\n", jogada.nome, jogada.id);
                    // Após jogar, gera nova peça e mantém a fila cheia
                    enfileirar(&fila, gerarPeca());
                } else {
                    printf("\n>> A fila está vazia!\n");
                }
                break;
            }

            case 2: { // Reservar peça (mover para a pilha)
                if (pilhaCheia(&pilha)) {
                    printf("\n>> A pilha de reserva está cheia!\n");
                } else if (!filaVazia(&fila)) {
                    Peca reservada = desenfileirar(&fila);
                    empilhar(&pilha, reservada);
                    printf("\n>> Peça [%c %d] reservada!\n", reservada.nome, reservada.id);
                    // Reposição automática na fila
                    enfileirar(&fila, gerarPeca());
                }
                break;
            }

            case 3: { // Usar peça reservada
                if (!pilhaVazia(&pilha)) {
                    Peca usada = desempilhar(&pilha);
                    printf("\n>> Peça reservada usada: [%c %d]\n", usada.nome, usada.id);
                } else {
                    printf("\n>> Nenhuma peça reservada disponível!\n");
                }
                break;
            }

            case 0:
                printf("\nEncerrando o programa...\n");
                break;

            default:
                printf("\n>> Opção inválida! Tente novamente.\n");
        }

    } while (opcao != 0);

    return 0;
}

// -------------------- Implementação das Funções --------------------

// Inicializa a fila vazia
void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->fim = -1;
    f->tamanho = 0;
}

// Inicializa a pilha vazia
void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

// Verifica se a fila está vazia
int filaVazia(Fila *f) {
    return f->tamanho == 0;
}

// Verifica se a fila está cheia
int filaCheia(Fila *f) {
    return f->tamanho == TAM_FILA;
}

// Verifica se a pilha está vazia
int pilhaVazia(Pilha *p) {
    return p->topo == -1;
}

// Verifica se a pilha está cheia
int pilhaCheia(Pilha *p) {
    return p->topo == TAM_PILHA - 1;
}

// Insere uma nova peça na fila (enqueue)
void enfileirar(Fila *f, Peca nova) {
    if (filaCheia(f)) {
        printf("Erro: Fila cheia.\n");
        return;
    }
    f->fim = (f->fim + 1) % TAM_FILA;
    f->pecas[f->fim] = nova;
    f->tamanho++;
}

// Remove uma peça da frente da fila (dequeue)
Peca desenfileirar(Fila *f) {
    Peca removida = f->pecas[f->inicio];
    f->inicio = (f->inicio + 1) % TAM_FILA;
    f->tamanho--;
    return removida;
}

// Empilha uma peça no topo da pilha
void empilhar(Pilha *p, Peca nova) {
    if (pilhaCheia(p)) {
        printf("Erro: Pilha cheia.\n");
        return;
    }
    p->pecas[++p->topo] = nova;
}

// Desempilha a peça do topo da pilha
Peca desempilhar(Pilha *p) {
    Peca removida = p->pecas[p->topo--];
    return removida;
}

// Exibe o estado atual da fila e da pilha
void exibirEstado(Fila *f, Pilha *p) {
    printf("\nFila de peças:\t");
    if (filaVazia(f)) {
        printf("[vazia]");
    } else {
        for (int i = 0; i < f->tamanho; i++) {
            int idx = (f->inicio + i) % TAM_FILA;
            printf("[%c %d] ", f->pecas[idx].nome, f->pecas[idx].id);
        }
    }

    printf("\nPilha de reserva\t(Topo -> Base): ");
    if (pilhaVazia(p)) {
        printf("[vazia]");
    } else {
        for (int i = p->topo; i >= 0; i--) {
            printf("[%c %d] ", p->pecas[i].nome, p->pecas[i].id);
        }
    }
    printf("\n");
}

// Gera uma nova peça com tipo aleatório e ID único
Peca gerarPeca() {
    static int proximoID = 0;  // contador global
    char tipos[] = {'I', 'O', 'T', 'L'};
    Peca nova;
    nova.nome = tipos[rand() % 4];
    nova.id = proximoID++;
    return nova;
}
