#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM_FILA 5   // Tamanho fixo da fila
#define TAM_PILHA 3  // Capacidade máxima da pilha

// Estrutura que representa uma peça de Tetris
typedef struct {
    char nome;  // Tipo ('I', 'O', 'T', 'L')
    int id;     // Identificador único
} Peca;

// Estrutura da fila circular
typedef struct {
    Peca pecas[TAM_FILA];
    int inicio;
    int fim;
    int tamanho;
} Fila;

// Estrutura da pilha (topo dinâmico)
typedef struct {
    Peca pecas[TAM_PILHA];
    int topo;
} Pilha;

// ---------- PROTÓTIPOS ----------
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
void trocarPeçaAtual(Fila *f, Pilha *p);
void trocaMultipla(Fila *f, Pilha *p);

// ---------- FUNÇÃO PRINCIPAL ----------
int main() {
    Fila fila;
    Pilha pilha;
    int opcao;

    srand(time(NULL));
    inicializarFila(&fila);
    inicializarPilha(&pilha);

    // Preenche a fila com 5 peças iniciais
    for (int i = 0; i < TAM_FILA; i++) {
        enfileirar(&fila, gerarPeca());
    }

    do {
        printf("\n=========================================\n");
        printf("        ESTADO ATUAL DAS PEÇAS\n");
        printf("=========================================\n");
        exibirEstado(&fila, &pilha);

        printf("\nOpções:\n");
        printf("1 - Jogar peça\n");
        printf("2 - Reservar peça\n");
        printf("3 - Usar peça reservada\n");
        printf("4 - Trocar peça atual (fila <-> pilha)\n");
        printf("5 - Troca múltipla (3 primeiras <-> 3 reservadas)\n");
        printf("6 - Visualizar estado\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: { // Jogar peça
                if (!filaVazia(&fila)) {
                    Peca jogada = desenfileirar(&fila);
                    printf("\n>> Peça jogada: [%c %d]\n", jogada.nome, jogada.id);
                    enfileirar(&fila, gerarPeca());
                } else {
                    printf("\n>> Fila vazia!\n");
                }
                break;
            }

            case 2: { // Reservar peça
                if (pilhaCheia(&pilha)) {
                    printf("\n>> Pilha cheia! Não é possível reservar mais peças.\n");
                } else if (!filaVazia(&fila)) {
                    Peca reservada = desenfileirar(&fila);
                    empilhar(&pilha, reservada);
                    printf("\n>> Peça [%c %d] movida da fila para a pilha de reserva.\n", reservada.nome, reservada.id);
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

            case 4: { // Trocar peça atual (fila <-> pilha)
                trocarPeçaAtual(&fila, &pilha);
                break;
            }

            case 5: { // Troca múltipla
                trocaMultipla(&fila, &pilha);
                break;
            }

            case 6: { // Mostrar estado
                exibirEstado(&fila, &pilha);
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

// ---------- FUNÇÕES AUXILIARES ----------

// Inicializa fila
void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->fim = -1;
    f->tamanho = 0;
}

// Inicializa pilha
void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

// Verificações básicas
int filaVazia(Fila *f) { return f->tamanho == 0; }
int filaCheia(Fila *f) { return f->tamanho == TAM_FILA; }
int pilhaVazia(Pilha *p) { return p->topo == -1; }
int pilhaCheia(Pilha *p) { return p->topo == TAM_PILHA - 1; }

// Operações da fila
void enfileirar(Fila *f, Peca nova) {
    if (filaCheia(f)) return;
    f->fim = (f->fim + 1) % TAM_FILA;
    f->pecas[f->fim] = nova;
    f->tamanho++;
}

Peca desenfileirar(Fila *f) {
    Peca removida = f->pecas[f->inicio];
    f->inicio = (f->inicio + 1) % TAM_FILA;
    f->tamanho--;
    return removida;
}

// Operações da pilha
void empilhar(Pilha *p, Peca nova) {
    if (pilhaCheia(p)) return;
    p->pecas[++p->topo] = nova;
}

Peca desempilhar(Pilha *p) {
    return p->pecas[p->topo--];
}

// Exibição do estado atual
void exibirEstado(Fila *f, Pilha *p) {
    printf("\nFila de peças:\t");
    if (filaVazia(f)) printf("[vazia]");
    else {
        for (int i = 0; i < f->tamanho; i++) {
            int idx = (f->inicio + i) % TAM_FILA;
            printf("[%c %d] ", f->pecas[idx].nome, f->pecas[idx].id);
        }
    }

    printf("\nPilha de reserva (Topo -> Base): ");
    if (pilhaVazia(p)) printf("[vazia]");
    else {
        for (int i = p->topo; i >= 0; i--) {
            printf("[%c %d] ", p->pecas[i].nome, p->pecas[i].id);
        }
    }
    printf("\n");
}

// Gera nova peça automaticamente
Peca gerarPeca() {
    static int proximoID = 0;
    char tipos[] = {'I', 'O', 'T', 'L'};
    Peca nova;
    nova.nome = tipos[rand() % 4];
    nova.id = proximoID++;
    return nova;
}

// Trocar peça atual da fila com topo da pilha
void trocarPeçaAtual(Fila *f, Pilha *p) {
    if (filaVazia(f) || pilhaVazia(p)) {
        printf("\n>> Impossível trocar! Certifique-se de ter pelo menos 1 peça na fila e na pilha.\n");
        return;
    }
    int idxFila = f->inicio;
    Peca temp = f->pecas[idxFila];
    f->pecas[idxFila] = p->pecas[p->topo];
    p->pecas[p->topo] = temp;
    printf("\n>> Peças trocadas entre a fila e a pilha!\n");
}

// Troca múltipla: 3 primeiras da fila ↔ 3 da pilha
void trocaMultipla(Fila *f, Pilha *p) {
    if (f->tamanho < 3 || p->topo < 2) {
        printf("\n>> Troca múltipla não possível! Fila ou pilha com menos de 3 peças.\n");
        return;
    }

    for (int i = 0; i < 3; i++) {
        int idxFila = (f->inicio + i) % TAM_FILA;
        Peca temp = f->pecas[idxFila];
        f->pecas[idxFila] = p->pecas[p->topo - i];
        p->pecas[p->topo - i] = temp;
    }

    printf("\n>> Troca múltipla realizada entre as três primeiras peças da fila e as três da pilha!\n");
}
