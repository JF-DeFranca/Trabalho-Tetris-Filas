#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM_FILA 5
#define TAM_PILHA 3

// ---------------------- ESTRUTURA DE DADOS ----------------------

typedef struct {
    char nome;  // tipo da peça ('I', 'O', 'T', 'L')
    int id;     // identificador único
} Peca;

// Fila circular
typedef struct {
    Peca elementos[TAM_FILA];
    int frente;
    int tras;
    int qtd;
} Fila;

// Pilha linear
typedef struct {
    Peca elementos[TAM_PILHA];
    int topo;
} Pilha;

// ---------------------- FUNÇÕES DE SUPORTE ----------------------

char gerarTipoPeca() {
    char tipos[] = {'I', 'O', 'T', 'L'};
    return tipos[rand() % 4];
}

Peca gerarPeca(int id) {
    Peca nova;
    nova.nome = gerarTipoPeca();
    nova.id = id;
    return nova;
}

// ---------------------- OPERAÇÕES DA FILA ----------------------

void inicializarFila(Fila *f) {
    f->frente = 0;
    f->tras = 0;
    f->qtd = 0;
}

int filaCheia(Fila *f) {
    return f->qtd == TAM_FILA;
}

int filaVazia(Fila *f) {
    return f->qtd == 0;
}

void enfileirar(Fila *f, Peca p) {
    if (!filaCheia(f)) {
        f->elementos[f->tras] = p;
        f->tras = (f->tras + 1) % TAM_FILA;
        f->qtd++;
    }
}

Peca desenfileirar(Fila *f) {
    Peca removida = {'-', -1};
    if (!filaVazia(f)) {
        removida = f->elementos[f->frente];
        f->frente = (f->frente + 1) % TAM_FILA;
        f->qtd--;
    }
    return removida;
}

Peca* frenteFila(Fila *f) {
    if (filaVazia(f)) return NULL;
    return &f->elementos[f->frente];
}

// ---------------------- OPERAÇÕES DA PILHA ----------------------

void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

int pilhaVazia(Pilha *p) {
    return p->topo == -1;
}

int pilhaCheia(Pilha *p) {
    return p->topo == TAM_PILHA - 1;
}

void empilhar(Pilha *p, Peca elemento) {
    if (!pilhaCheia(p)) {
        p->topo++;
        p->elementos[p->topo] = elemento;
    }
}

Peca desempilhar(Pilha *p) {
    Peca removida = {'-', -1};
    if (!pilhaVazia(p)) {
        removida = p->elementos[p->topo];
        p->topo--;
    }
    return removida;
}

Peca* topoPilha(Pilha *p) {
    if (pilhaVazia(p)) return NULL;
    return &p->elementos[p->topo];
}

// ---------------------- EXIBIÇÃO ----------------------

void exibirEstado(Fila *f, Pilha *p) {
    printf("\n-------------------- ESTADO ATUAL --------------------\n");
    printf("Fila de peças:\t");
    int i, idx = f->frente;
    for (i = 0; i < f->qtd; i++) {
        printf("[%c %d] ", f->elementos[idx].nome, f->elementos[idx].id);
        idx = (idx + 1) % TAM_FILA;
    }
    printf("\nPilha de reserva (Topo -> base): ");
    for (i = p->topo; i >= 0; i--) {
        printf("[%c %d] ", p->elementos[i].nome, p->elementos[i].id);
    }
    printf("\n------------------------------------------------------\n");
}

// ---------------------- OPERAÇÕES PRINCIPAIS ----------------------

void jogarPeca(Fila *fila, int *idGlobal) {
    if (!filaVazia(fila)) {
        Peca usada = desenfileirar(fila);
        printf("Peça jogada: [%c %d]\n", usada.nome, usada.id);
        enfileirar(fila, gerarPeca((*idGlobal)++)); // gera nova peça
    } else {
        printf("Fila vazia! Não há peça para jogar.\n");
    }
}

void reservarPeca(Fila *fila, Pilha *pilha, int *idGlobal) {
    if (filaVazia(fila)) {
        printf("Fila vazia!\n");
        return;
    }
    if (pilhaCheia(pilha)) {
        printf("Pilha cheia! Não é possível reservar mais.\n");
        return;
    }
    Peca p = desenfileirar(fila);
    empilhar(pilha, p);
    printf("Peça [%c %d] movida para reserva.\n", p.nome, p.id);
    enfileirar(fila, gerarPeca((*idGlobal)++));
}

void usarPecaReservada(Pilha *pilha) {
    if (pilhaVazia(pilha)) {
        printf("Pilha vazia! Nenhuma peça reservada disponível.\n");
        return;
    }
    Peca usada = desempilhar(pilha);
    printf("Peça reservada usada: [%c %d]\n", usada.nome, usada.id);
}

void trocarPecaAtual(Fila *fila, Pilha *pilha) {
    if (filaVazia(fila) || pilhaVazia(pilha)) {
        printf("Não há peças suficientes para troca.\n");
        return;
    }
    Peca *f = frenteFila(fila);
    Peca *t = topoPilha(pilha);
    Peca temp = *f;
    *f = *t;
    *t = temp;
    printf("Peças trocadas entre fila e pilha!\n");
}

void trocaMultipla(Fila *fila, Pilha *pilha) {
    if (fila->qtd < 3 || pilha->topo < 2) {
        printf("Não há peças suficientes para troca múltipla!\n");
        return;
    }

    for (int i = 0; i < 3; i++) {
        int idx = (fila->frente + i) % TAM_FILA;
        Peca temp = fila->elementos[idx];
        fila->elementos[idx] = pilha->elementos[pilha->topo - i];
        pilha->elementos[pilha->topo - i] = temp;
    }

    printf("Troca múltipla realizada com sucesso!\n");
}

// ---------------------- MENU PRINCIPAL ----------------------

int main() {
    srand(time(NULL));

    Fila fila;
    Pilha pilha;
    int idGlobal = 0;
    int opcao;

    inicializarFila(&fila);
    inicializarPilha(&pilha);

    // Inicializa a fila cheia
    for (int i = 0; i < TAM_FILA; i++) {
        enfileirar(&fila, gerarPeca(idGlobal++));
    }

    do {
        exibirEstado(&fila, &pilha);
        printf("\nOpções disponíveis:\n");
        printf("1 - Jogar peça da frente da fila\n");
        printf("2 - Enviar peça da fila para a pilha de reserva\n");
        printf("3 - Usar peça da pilha de reserva\n");
        printf("4 - Trocar peça da frente da fila com o topo da pilha\n");
        printf("5 - Trocar os 3 primeiros da fila com as 3 peças da pilha\n");
        printf("0 - Sair\n");
        printf("Opção escolhida: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: jogarPeca(&fila, &idGlobal); break;
            case 2: reservarPeca(&fila, &pilha, &idGlobal); break;
            case 3: usarPecaReservada(&pilha); break;
            case 4: trocarPecaAtual(&fila, &pilha); break;
            case 5: trocaMultipla(&fila, &pilha); break;
            case 0: printf("Encerrando o programa...\n"); break;
            default: printf("Opção inválida!\n");
        }

    } while (opcao != 0);

    return 0;
}