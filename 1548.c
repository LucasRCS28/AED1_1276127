/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Lucas Rodrigues Camargo Soares
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1548
Data        : 05/12/2026
Objetivo    :  reordenar os estudantes por nota
Dificuldade :  Facil
Uso de IA   : nenhum
-------------------------------------------------------------------------- */
#include <stdlib.h>
#include <stdio.h>
typedef struct Fila {
    int N,T;
    struct Fila *p;
} Fila;
Fila *Criar(Fila *F,int N,int P){
    Fila *aux = malloc(sizeof(Fila));
    aux->N = N;
    aux->T = P;
    if (F==NULL){
        aux->p = NULL;
        return aux;
    }
    aux->p = F;
    return aux;
}
int Reordenamento(Fila *C,int S){
    Fila *aux1 = C,*aux2 = C,*aux3 = C;
    int ex;
    if (aux1==NULL) return 1;
    if (aux1->p==NULL) return 1;
    for (int i = 0; i < S; i++){
        for (int u = 0; u < S-i; u++){
            if(aux2->p!=NULL)aux2 = aux2->p;
            else break;
            if (aux3->N<aux2->N){
                aux3 = aux2;
            }
        }
        if(aux3 != aux1){
            ex = aux1->N;
            aux1->N = aux3->N;
            aux3->N = ex;
            ex = aux1->T;
            aux1->T = aux3->T;
            aux3->T = ex;
        }
        if(aux1->p!=NULL) {
            aux1 = aux1->p;
            aux2 = aux1;
            aux3 = aux2;
        }
    }
    aux1 = C;
    ex = S;
    for (int i = 0; i < S; i++) {
        if (aux1->T != i) {
            ex--;
        }
        aux2 = aux1->p;
        free(aux1);
        aux1 = aux2;
        if (aux1 == NULL) break;
    }
    return ex;
}
int main(){
    int N,M,tx;
    Fila *F;
    scanf(" %d",&N);
    for (int i = 0; i < N; i++){
        F = NULL;
        scanf(" %d",&M);
        for (int u = 0; u < M; u++){
            scanf(" %d", &tx);
            F = Criar(F,tx,u);
        }
        printf("%d\n",Reordenamento(F,M));
    }
    
}