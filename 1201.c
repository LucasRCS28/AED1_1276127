/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Lucas Rodrigues Camargo Soares
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Data        : 1/12/2026
Objetivo    : operações em arvore binaria
Dificuldade : medio
Uso de IA   : tinha um codigo parecido ja feito comigo então pegei a ideia e implimentei aqui, deu certo apenas fiquei sem saber porque deu compilation error no beecrowd enTão joguei para IA debugar e eu tinha errada algumas coisas envolvendo ponteiro.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct No {
    int v;
    struct No *e, *d;
} No;
No *novo(int v) {
    No *n = (No *)malloc(sizeof(No));
    n->v = v;
    n->e = n->d = NULL;
    return n;
}
No *ins(No *r, int v) {
    if (!r) return novo(v);
    if (v < r->v) r->e = ins(r->e, v);
    else if (v > r->v) r->d = ins(r->d, v);
    return r;
}
int bus(No *r, int v) {
    if (!r) return 0;
    if (r->v == v) return 1;
    return v < r->v ? bus(r->e, v) : bus(r->d, v);
}
No *max(No *r) {
    while (r->d) r = r->d;
    return r;
}
No *rem(No *r, int v) {
    if (!r) return NULL;
    if (v < r->v) r->e = rem(r->e, v);
    else if (v > r->v) r->d = rem(r->d, v);
    else {
        if (!r->e) {
            No *t = r->d;
            free(r);
            return t;
        }
        if (!r->d) {
            No *t = r->e;
            free(r);
            return t;
        }
        No *t = max(r->e);
        r->v = t->v;
        r->e = rem(r->e, t->v);
    }
    return r;
}
void inf(No *r, int *pri) {
    if (r) {
        inf(r->e, pri);
        if (!(*pri)) printf(" ");
        printf("%d", r->v);
        *pri = 0;
        inf(r->d, pri);
    }
}
void pre(No* r, int* pri) {
    if (r) {
        if (!(*pri)) printf(" ");
        printf("%d", r->v);
        *pri = 0;
        pre(r->e, pri);
        pre(r->d, pri);
    }
}

void pos(No* r, int* pri) {
    if (r) {
        pos(r->e, pri);
        pos(r->d, pri);
        if (!(*pri)) printf(" ");
        printf("%d", r->v);
        *pri = 0;
    }
}
void lib(No *r) {
    if (r) {
        lib(r->e);
        lib(r->d);
        free(r);
    }
}
int main() {
    No *r = NULL;
    char cmd[15];
    int v, pri;
    while (scanf("%s", cmd) != EOF) {
        if (!strcmp(cmd, "I")) {
            scanf("%d", &v);
            r = ins(r, v);
        } else if (!strcmp(cmd, "P")) {
            scanf("%d", &v);
            printf("%d %s\n", v, bus(r, v) ? "existe" : "nao existe");
        } else if (!strcmp(cmd, "R")) {
            scanf("%d", &v);
            r = rem(r, v);
        } else if (!strcmp(cmd, "INFIXA")) {
            pri = 1;
            inf(r, &pri);
            printf("\n");
        } else if (!strcmp(cmd, "PREFIXA")) {
            pri = 1;
            pre(r, &pri);
            printf("\n");
        } else if (!strcmp(cmd, "POSFIXA")) {
            pri = 1;
            pos(r, &pri);
            printf("\n");
        }
    }
    lib(r);
    return 0;
}