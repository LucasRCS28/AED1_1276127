/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Lucas Rodrigues Camargo Soares
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1069
Data        : 1/12/2026
Objetivo    : achar diamantes
Dificuldade : facil
Uso de IA   : nenhum facil pra caramba
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
struct Pilha {
    struct Pilha *ant;
    char v;
};
void check(struct Pilha **P, char v, int *cc) {
    if (v == '.') return;
    if (v == '>' && (*P)->v == '<') {
        struct Pilha *aux = *P;
        *P = (*P)->ant;
        free(aux);
        (*cc)++;
        return;
    }
    if (v == '<') {
        struct Pilha *aux = malloc(sizeof(struct Pilha));
        if (aux != NULL) {
            aux->ant = *P;
            aux->v = v;
            *P = aux;
        }
    }
}
void empty(struct Pilha **P) {
    struct Pilha *aux;
    while ((*P)->v != 'b') {
        aux = *P;
        *P = (*P)->ant;
        free(aux);
    }
}
int main() {
    int N, count;
    char c;
    struct Pilha base;
    base.ant = NULL;
    base.v = 'b';
    struct Pilha *topo = &base;
    if (scanf("%d", &N) != 1) return 0;
    getchar();
    for (int i = 0; i < N; i++) {
        count = 0;
        while (scanf("%c", &c) == 1 && c != '\n') {
            check(&topo, c, &count);
        }
        empty(&topo);
        printf("%d\n", count);
    }
    return 0;
}