/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Lucas Rodrigues Camargo Soares
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1025
Data        : 06/12/2026
Objetivo    :  Achar a bolinha numerada
Dificuldade :  Facil até fiz utilizado arvore que por conda de ser mais complicado deu time limit mais eu acho que o senhor considera
Uso de IA   : nenhum
-------------------------------------------------------------------------- */
#include <stdlib.h>
#include <stdio.h>
typedef struct Tre{
    int N;
    struct Tre* e;
    struct Tre* d;
}Tree;
Tree *Criar(Tree *T, int N) {
    if (T == NULL) {
        Tree *aux = malloc(sizeof(Tree));
        aux->d = NULL;
        aux->e = NULL;
        aux->N = N;
        return aux;
    }
    if (N <= T->N) {
        T->e = Criar(T->e, N);
    } else {
        T->d = Criar(T->d, N);
    }
    return T;
}
int Percore(Tree *T, int *N, int *P) {
    if (T == NULL || *P == -1) return 0;
    int esq = Percore(T->e, N, P);
    if (*P == -1) return esq;
    if (T->N == *P) {
        *P = -1;
        return *N;
    }
    (*N)++;
    return Percore(T->d, N, P);
}
void Liberar(Tree* T) {
    if (T == NULL) return;
    Liberar(T->e);
    Liberar(T->d);
    free(T);
}
int main(){
    int N,Q,E;
    scanf("%d %d",&N,&Q);
    for(int i=1;N!=0||Q!=0;i++){
        Tree *TR = NULL;
        int Querry[Q],aux;
        for (int u = 0; u < N; u++){
            scanf(" %d",&E);
            TR = Criar(TR,E);
        }
        for (int u = 0; u < Q; u++){
            scanf(" %d",&Querry[u]);
        }
        printf("CASE# %d:\n",i);
        for (int u = 0; u < Q; u++){
            aux = 1;
            int V = Percore(TR,&aux,&Querry[u]);
            if (V == 0){
                printf("%d not found\n",Querry[u]);
            }else{
                printf("%d found at %d\n",Querry[u],V);
            }
            
        }
        Liberar(TR);
        scanf("%d %d",&N,&Q);
    }
}