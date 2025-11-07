#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 5  // tamanho fixo da fila

// ----------------------
// Estrutura da Peça
// ----------------------
typedef struct {
    char nome;  // tipo da peça (I, O, T, L)
    int id;     // identificador único
} Peca;

// ----------------------
// Estrutura da Fila
// ----------------------
typedef struct {
    Peca pecas[MAX];
    int inicio;
    int fim;
    int tamanho;
} Fila;

// ----------------------
// Protótipos das funções
// ----------------------
void inicializarFila(Fila *fila);
int filaVazia(Fila *fila);
int filaCheia(Fila *fila);
void enfileirar(Fila *fila, Peca novaPeca);
void desenfileirar(Fila *fila);
void exibirFila(Fila *fila);
Peca gerarPeca();

// ----------------------
// Função principal
// ----------------------
int main() {
    Fila fila;
    int opcao;
    int contadorID = 0; // controla os IDs únicos

    srand(time(NULL)); // inicializa gerador de números aleatórios
    inicializarFila(&fila);

    // Inicializa a fila com 5 peças
    for (int i = 0; i < MAX; i++) {
        enfileirar(&fila, gerarPeca());
        fila.pecas[fila.fim - 1].id = contadorID++;
    }

    do {
        printf("\n=========================\n");
        printf("   Fila de Peças Tetris\n");
        printf("=========================\n");
        exibirFila(&fila);

        printf("\nOpções:\n");
        printf("1 - Jogar peça (dequeue)\n");
        printf("2 - Inserir nova peça (enqueue)\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                desenfileirar(&fila);
                break;
            case 2: {
                if (!filaCheia(&fila)) {
                    Peca nova = gerarPeca();
                    nova.id = contadorID++;
                    enfileirar(&fila, nova);
                } else {
                    printf("\n  Fila cheia! Jogue uma peça antes de adicionar outra.\n");
                }
                break;
            }
            case 0:
                printf("\nEncerrando o programa...\n");
                break;
            default:
                printf("\nOpção inválida!\n");
        }

    } while (opcao != 0);

    return 0;
}

// ----------------------
// Inicializa a fila
// ----------------------
void inicializarFila(Fila *fila) {
    fila->inicio = 0;
    fila->fim = 0;
    fila->tamanho = 0;
}

// ----------------------
// Verifica se a fila está vazia
// ----------------------
int filaVazia(Fila *fila) {
    return (fila->tamanho == 0);
}

// ----------------------
// Verifica se a fila está cheia
// ----------------------
int filaCheia(Fila *fila) {
    return (fila->tamanho == MAX);
}

// ----------------------
// Insere uma peça no final (enqueue)
// ----------------------
void enfileirar(Fila *fila, Peca novaPeca) {
    if (filaCheia(fila)) {
        printf("\n  Não é possível inserir: fila cheia.\n");
        return;
    }
    fila->pecas[fila->fim] = novaPeca;
    fila->fim = (fila->fim + 1) % MAX;
    fila->tamanho++;
}

// ----------------------
// Remove a peça da frente (dequeue)
// ----------------------
void desenfileirar(Fila *fila) {
    if (filaVazia(fila)) {
        printf("\n  Fila vazia! Nenhuma peça para jogar.\n");
        return;
    }
    Peca removida = fila->pecas[fila->inicio];
    printf("\n Peça jogada: [%c %d]\n", removida.nome, removida.id);
    fila->inicio = (fila->inicio + 1) % MAX;
    fila->tamanho--;
}

// ----------------------
// Exibe o estado atual da fila
// ----------------------
void exibirFila(Fila *fila) {
    if (filaVazia(fila)) {
        printf("\n(Fila vazia)\n");
        return;
    }
    printf("\nFila de peças:\n");
    int i, idx;
    for (i = 0; i < fila->tamanho; i++) {
        idx = (fila->inicio + i) % MAX;
        printf("[%c %d] ", fila->pecas[idx].nome, fila->pecas[idx].id);
    }
    printf("\n");
}

// ----------------------
// Gera uma nova peça aleatória
// ----------------------
Peca gerarPeca() {
    Peca p;
    char tipos[] = {'I', 'O', 'T', 'L'};
    p.nome = tipos[rand() % 4];
    // O id será atribuído no main para garantir sequência
    p.id = 0;
    return p;
}