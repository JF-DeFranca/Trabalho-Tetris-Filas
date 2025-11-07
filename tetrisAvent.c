#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FILA 5   // tamanho fixo da fila de peças
#define MAX_PILHA 3  // capacidade máxima da pilha de reserva

// ----------------------
// Estrutura da Peça
// ----------------------
typedef struct {
    char nome;  // tipo da peça (I, O, T, L)
    int id;     // identificador único
} Peca;

// ----------------------
// Estrutura da Fila Circular
// ----------------------
typedef struct {
    Peca pecas[MAX_FILA];
    int inicio;
    int fim;
    int tamanho;
} Fila;

// ----------------------
// Estrutura da Pilha
// ----------------------
typedef struct {
    Peca pecas[MAX_PILHA];
    int topo;
} Pilha;

// ----------------------
// Protótipos das Funções
// ----------------------
void inicializarFila(Fila *fila);
void inicializarPilha(Pilha *pilha);
int filaVazia(Fila *fila);
int filaCheia(Fila *fila);
int pilhaVazia(Pilha *pilha);
int pilhaCheia(Pilha *pilha);
void enfileirar(Fila *fila, Peca novaPeca);
Peca desenfileirar(Fila *fila);
void empilhar(Pilha *pilha, Peca p);
Peca desempilhar(Pilha *pilha);
Peca gerarPeca();
void exibirEstado(Fila *fila, Pilha *pilha);

// ----------------------
// Função principal
// ----------------------
int main() {
    Fila fila;
    Pilha pilha;
    int opcao;
    int contadorID = 0; // controle dos IDs únicos

    srand(time(NULL)); // inicializa gerador de números aleatórios

    inicializarFila(&fila);
    inicializarPilha(&pilha);

    // Preenche a fila inicial com 5 peças
    for (int i = 0; i < MAX_FILA; i++) {
        Peca nova = gerarPeca();
        nova.id = contadorID++;
        enfileirar(&fila, nova);
    }

    do {
        printf("\n=============================\n");
        printf("     ESTADO ATUAL DO JOGO\n");
        printf("=============================\n");
        exibirEstado(&fila, &pilha);

        printf("\nOpções de ação:\n");
        printf("1 - Jogar peça (remover da fila)\n");
        printf("2 - Reservar peça (mover da fila para a pilha)\n");
        printf("3 - Usar peça reservada (remover do topo da pilha)\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: { // Jogar peça
                if (!filaVazia(&fila)) {
                    Peca jogada = desenfileirar(&fila);
                    printf("\n🎮 Peça jogada: [%c %d]\n", jogada.nome, jogada.id);

                    // Gera nova peça e mantém a fila sempre cheia
                    Peca nova = gerarPeca();
                    nova.id = contadorID++;
                    enfileirar(&fila, nova);
                } else {
                    printf("\n Fila vazia!\n");
                }
                break;
            }
            case 2: { // Reservar peça
                if (pilhaCheia(&pilha)) {
                    printf("\n Pilha cheia! Use uma peça antes de reservar outra.\n");
                } else if (!filaVazia(&fila)) {
                    Peca reservada = desenfileirar(&fila);
                    empilhar(&pilha, reservada);
                    printf("\n Peça reservada: [%c %d]\n", reservada.nome, reservada.id);

                    // Gera nova peça para manter a fila completa
                    Peca nova = gerarPeca();
                    nova.id = contadorID++;
                    enfileirar(&fila, nova);
                }
                break;
            }
            case 3: { // Usar peça reservada
                if (pilhaVazia(&pilha)) {
                    printf("\n Pilha vazia! Nenhuma peça reservada.\n");
                } else {
                    Peca usada = desempilhar(&pilha);
                    printf("\n Peça usada da reserva: [%c %d]\n", usada.nome, usada.id);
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
// Funções de inicialização
// ----------------------
void inicializarFila(Fila *fila) {
    fila->inicio = 0;
    fila->fim = 0;
    fila->tamanho = 0;
}
void inicializarPilha(Pilha *pilha) {
    pilha->topo = -1;
}

// ----------------------
// Funções auxiliares de verificação
// ----------------------
int filaVazia(Fila *fila) { return fila->tamanho == 0; }
int filaCheia(Fila *fila) { return fila->tamanho == MAX_FILA; }
int pilhaVazia(Pilha *pilha) { return pilha->topo == -1; }
int pilhaCheia(Pilha *pilha) { return pilha->topo == MAX_PILHA - 1; }

// ----------------------
// Operações da Fila
// ----------------------
void enfileirar(Fila *fila, Peca novaPeca) {
    if (filaCheia(fila)) {
        printf("\n Fila cheia!\n");
        return;
    }
    fila->pecas[fila->fim] = novaPeca;
    fila->fim = (fila->fim + 1) % MAX_FILA;
    fila->tamanho++;
}
Peca desenfileirar(Fila *fila) {
    Peca removida = {' ', -1};
    if (filaVazia(fila)) {
        printf("\n Fila vazia!\n");
        return removida;
    }
    removida = fila->pecas[fila->inicio];
    fila->inicio = (fila->inicio + 1) % MAX_FILA;
    fila->tamanho--;
    return removida;
}

// ----------------------
// Operações da Pilha
// ----------------------
void empilhar(Pilha *pilha, Peca p) {
    if (pilhaCheia(pilha)) {
        printf("\n Pilha cheia!\n");
        return;
    }
    pilha->pecas[++pilha->topo] = p;
}
Peca desempilhar(Pilha *pilha) {
    Peca removida = {' ', -1};
    if (pilhaVazia(pilha)) {
        printf("\n Pilha vazia!\n");
        return removida;
    }
    removida = pilha->pecas[pilha->topo--];
    return removida;
}

// ----------------------
// Gera uma nova peça aleatória
// ----------------------
Peca gerarPeca() {
    Peca p;
    char tipos[] = {'I', 'O', 'T', 'L'};
    p.nome = tipos[rand() % 4];
    p.id = 0;
    return p;
}

// ----------------------
// Exibe o estado atual do jogo
// ----------------------
void exibirEstado(Fila *fila, Pilha *pilha) {
    printf("\nFila de peças: ");
    if (filaVazia(fila))
        printf("(vazia)");
    else {
        for (int i = 0; i < fila->tamanho; i++) {
            int idx = (fila->inicio + i) % MAX_FILA;
            printf("[%c %d] ", fila->pecas[idx].nome, fila->pecas[idx].id);
        }
    }

   printf("\nPilha de reserva: ");
if (pilhaVazia(pilha))
    printf("(vazia)");
else {
    for (int i = pilha->topo; i >= 0; i--) {
        printf("[%c %d] ", pilha->pecas[i].nome, pilha->pecas[i].id);
    }
}
printf("\n");

}