#include <stdio.h>
#include <stdlib.h>

#define ARQ "historico.bin"
#define ARQ_FILA "fila.bin"

typedef struct {
    int id;
    char desc[100];
} Acao;

typedef struct No {
    Acao dado;
    struct No *prox;
} No;

typedef struct {
    No *topo;
} Pilha;

typedef struct {
    int id;
    char nome[50];
} Jogador;

typedef struct NoFila {
    Jogador dado;
    struct NoFila *prox;
} NoFila;

typedef struct {
    NoFila *inicio;
    NoFila *fim;
} Fila;



void inicializar(Pilha *p) {
    p->topo = NULL;
}

int esta_vazia(Pilha *p) { 
    return p->topo == NULL;
 }

int push(Pilha *p, Acao a) {
    No *novo = malloc(sizeof(No));
    if (novo == NULL) return 0;

    novo->dado = a;
    novo->prox = p->topo;
    p->topo = novo;
    return 1;
}

void exibir(Pilha *p) {
    if (p->topo == NULL) {
        printf("Pilha vazia.\n");
        return;
    }

    for (No *atual = p->topo; atual != NULL; atual = atual->prox) {
        printf("[%d] %s\n", atual->dado.id, atual->dado.desc);
    }
}

int peek (Pilha *p, Acao *topo) {
    if (esta_vazia(p)) return 0;
    *topo = p->topo->dado;
    return 1;
}

int pop(Pilha *p, Acao *removida) {
    if (p->topo == NULL) return 0;

    No *aux = p->topo;
    *removida = aux->dado;
    p->topo = aux->prox;
    free(aux);
    return 1;
}

void inverte(Pilha *p) {
    No *ant = NULL, *atual = p->topo, *prox;
    while (atual) {
        prox = atual->prox;
        atual->prox = ant;
        ant = atual;
        atual = prox;
    }
    p->topo = ant;
}

int salva(Pilha *p, const char *nome) {
    FILE *f = fopen(nome, "wb");
    if (!f) return 0;
    for (No *n = p->topo; n; n = n->prox) {
        if (fwrite(&n->dado, sizeof(Acao), 1, f) != 1) {
            fclose(f);
            return 0;
        }
    }
    return fclose(f) == 0;
}

int carregar(Pilha *p, const char *nome, int *id) {
    FILE *f = fopen(nome, "rb");
    if (!f) return 0; 
    Acao a;
    while (fread(&a, sizeof(Acao), 1, f) == 1) {
        if (!push(p, a)) { fclose(f); return 0; }
        if (a.id >= *id) *id = a.id + 1;
    }
    int ok = !ferror(f);
    fclose(f);
    inverte(p);
    return ok;
}

void inicializar_fila(Fila *f) {
    f->inicio = NULL;
    f->fim = NULL;
}

int fila_vazia(Fila *f) {
    return f->inicio == NULL;
}

int peek_fila(Fila *f, Jogador *proximo) {
    if (fila_vazia(f)) return 0;
    *proximo = f->inicio->dado;
    return 1;
}

int enfileirar(Fila *f, Jogador j) {
    NoFila *novo = malloc(sizeof(NoFila));
    if (novo == NULL) return 0;

    novo->dado = j;
    novo->prox = NULL;

    if (f->fim != NULL) {
        f->fim->prox = novo; 
    } else {
        f->inicio = novo;    
    }
    f->fim = novo;
    return 1;
}

int desenfileirar(Fila *f, Jogador *removido) {
    if (f->inicio == NULL) return 0;

    NoFila *aux = f->inicio;
    *removido = aux->dado;
    f->inicio = aux->prox;

    if (f->inicio == NULL) {
        f->fim = NULL;
    }

    free(aux);
    return 1;
}

void exibir_fila(Fila *f) {
    if (f->inicio == NULL) {
        printf("Fila vazia.\n");
        return;
    }

    for (NoFila *atual = f->inicio; atual != NULL; atual = atual->prox) {
        printf("[%d] %s\n", atual->dado.id, atual->dado.nome);
    }
}

//Q57
int salva_fila(Fila *f, const char *nome) {
    FILE *arq = fopen(nome, "wb");
    if (!arq) return 0;
    for (NoFila *n = f->inicio; n; n = n->prox) {
        if (fwrite(&n->dado, sizeof(Jogador), 1, arq) != 1) {
            fclose(arq);
            return 0;
        }
    }
    return fclose(arq) == 0;
}
int carregar_fila(Fila *f, const char *nome, int *id_jogador) {
    FILE *arq = fopen(nome, "rb");
    if (!arq) return 0; 
    Jogador j;
    while (desenfileirar(f, &j)) {}
    while (fread(&j, sizeof(Jogador), 1, arq) == 1) {
        if (!enfileirar(f, j)) {
            fclose(arq);
            return 0;
        }
        if (j.id >= *id_jogador) *id_jogador = j.id + 1;
    }
    int ok = !ferror(arq);
    fclose(arq);
    return ok;
}

int main(void) {
    Pilha p;
    Fila f;
    Acao r;
    Acao a;
    Jogador jr, j;

    inicializar(&p);
    inicializar_fila(&f);
    int op = -1, id = 1,id_jogador = 1;

    inicializar(&p);
    if (carregar(&p, ARQ, &id)) printf("Historico carregado.\n");
    if (carregar_fila(&f, ARQ_FILA, &id_jogador)) printf("Fila carregada.\n");

    printf("| Pilha vazia | \n");
    exibir(&p);
    printf("Pop em que a pilha vazia retornou: %d\n\n", pop(&p, &r));

    printf("| Um elemento |\n");
    push(&p, (Acao){1, "Abriu o atendimento"});
    exibir(&p);
    if (pop(&p, &r)) printf("Removido: [%d] %s\n", r.id, r.desc);
    printf("Pop após esvaziar a pilha retornou: %d\n\n", pop(&p, &r));

    printf("| Varios elementos |\n");
    push(&p, (Acao){1, "Número de telefone"});
    push(&p, (Acao){2, "Endereco"});
    push(&p, (Acao){3, "Emitiu boleto"});
    exibir(&p);

    printf("Removendo todos os elementos:\n");
    while (pop(&p, &r)) {
        printf("Removido: [%d] %s\n", r.id, r.desc);
    }

    printf("\n| Fila vazia |\n");
    exibir_fila(&f);
    printf("Desenfileirar em fila vazia retornou: %d\n\n", desenfileirar(&f, &jr));

    printf("| Fila: Um elemento |\n");
    enfileirar(&f, (Jogador){1, "Lucas"});
    exibir_fila(&f);
    if (desenfileirar(&f, &jr)) printf("Atendido: [%d] %s\n", jr.id, jr.nome);
    printf("Desenfileirar apos esvaziar a fila retornou: %d\n\n", desenfileirar(&f, &jr));

    printf("| Fila: Varios elementos |\n");
    enfileirar(&f, (Jogador){1, "Mariana"});
    enfileirar(&f, (Jogador){2, "Carlos"});
    enfileirar(&f, (Jogador){3, "Beatriz"});
    exibir_fila(&f);

    printf("Atendendo todos os jogadores:\n");
    while (desenfileirar(&f, &jr)) {
        printf("Atendido: [%d] %s\n", jr.id, jr.nome);
    }

    while (op != 0) {
        printf("\n Status: \n");
        printf("Proximo Fila : ");
        if (peek_fila(&f, &j)) printf("[%d] %s\n", j.id, j.nome);
        else printf("Vazia\n");

        if (peek(&p, &a)) {
            printf("\nTopo da Pilha: [%d] %s\n", a.id, a.desc);
        } else {
            printf("\nPilha vazia.\n");
        }

        printf("--- PILHA ---\n");
        printf("1-Push|Cadastrar Jogador 2-Peek|Consultar Fila  3-Pop|Atender Jogador  4-Exibir Pilha|Histórico  5-Inverter\n");
        printf("--- FILA DE SUPORTE ---\n");
        printf("6-Entrar na Fila  7-Atender Jogador  8-Exibir Fila\n");
        printf("0-Salvar Pilha e Sair\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &op) != 1) break;

        if (op >= 2 && op <= 5 && esta_vazia(&p)) {
            printf("Operacao invalida: pilha vazia.\n");
            continue;
        }
        if ((op == 7 || op == 8) && fila_vazia(&f)) {
            printf("Operacao invalida: fila vazia.\n");
            continue;
        }

        switch (op) {
            case 1:
                a.id = id++;
                printf("Acao: ");
                scanf(" %99[^\n]", a.desc);
                if (!push(&p, a)) printf("Erro de memoria.\n");
                break;

            case 2:
                printf("Antes:\n");  exibir(&p);
                if (peek(&p, &a))    printf("Peek -> [%d] %s\n", a.id, a.desc);
                printf("Depois:\n"); exibir(&p);
                break;

            case 3:
                if (pop(&p, &a)) printf("Desfeito: [%d] %s\n", a.id, a.desc);
                break;

            case 4:
                exibir(&p);
                break;

            case 5:
                inverte(&p);
                exibir(&p);
                break;
            case 6:
                j.id = id_jogador++;
                printf("Nome do jogador: ");
                scanf(" %49[^\n]", j.nome);
                if (!enfileirar(&f, j)) printf("Erro de memoria.\n");
                break;
            case 7: {
                char conf;
                if (!peek_fila(&f, &j)) {
                    printf("Fila vazia.\n");
                    break;
                }
                printf("\nProximo jogador: [%d] %s\n", j.id, j.nome);
                printf("Confirmar atendimento? (s/n): ");
                scanf(" %c", &conf);
                if (conf == 's' || conf == 'S') {
                    if (desenfileirar(&f, &jr)) {
                        a.id = id++;
                        snprintf(a.desc, sizeof(a.desc), "Atendimento concluido: [%d] %s", jr.id, jr.nome);
                        if (!push(&p, a)) {
                            printf("Erro de memoria ao registrar na pilha.\n");
                        }
                        printf("\n| Nova Fila |\n");
                        exibir_fila(&f);
                        printf("| Novo Topo da Pilha |\n");
                        if (peek(&p, &a)) {
                            printf("[%d] %s\n", a.id, a.desc);
                        }}
                } else {
                    printf("Atendimento cancelado. Jogador permanece na fila.\n");
                }
                break;
            }
            case 8:
                exibir_fila(&f);
                break;
            case 0:
                if (!salva(&p, ARQ)) printf("Erro de salvamento.\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }
    }

    while (pop(&p, &a)) {}

    while (op != 0) {
        if (peek(&p, &a)) {
            printf("\nTopo: [%d] %s\n", a.id, a.desc);
        }else{
            printf("\nPilha vazia.\n");
        }

        printf("1-Push 2-Peek 3-Pop 4-Exibir 5-Inverter 0-Salvar e Sair: ");
        if (scanf("%d", &op) != 1) break;

        if (op >= 2 && op <= 5 && esta_vazia(&p)) {
            printf("Operacao invalida: pilha vazia.\n");
            continue;
        }

        switch (op) {
            case 1:
                a.id = id++;
                printf("Acao: ");
                scanf(" %99[^\n]", a.desc);
                if (!push(&p, a)) printf("Erro de memoria.\n");
                break;
            case 2:
                if (peek(&p, &a)) printf("Consulta: [%d] %s\n", a.id, a.desc);
                break;
            case 3:
                if (pop(&p, &a)) printf("Removido: [%d] %s\n", a.id, a.desc);
                break;
            case 4:
                exibir(&p);
                break;
            case 5:
                inverte(&p);
                exibir(&p);
                break;
            case 0:
                if (!salva(&p, ARQ)) printf("Erro de salvamento.\n");
                break;
        }
    }

    while (pop(&p, &a)) {}
    while (desenfileirar(&f, &jr)) {}
    return 0;
}
