/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Lucas Rodrigues Camargo Soares
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1466
Data        : 05/12/2026
Objetivo    :  cria uma tree e printala por nivel
Dificuldade :  Medio-Dificil
Uso de IA   : Ate que deu pra fazer sem
-------------------------------------------------------------------------- */
#include <stdlib.h>
#include <stdio.h>
typedef struct Tre {
    struct Tre *e,*d;
    int n;
} Tre;
Tre *Criar(Tre *Base,int v){
    if(Base == NULL){
        Tre *aux = malloc(sizeof(Tre));
        aux->e = NULL;
        aux->d = NULL;
        aux->n = v;
        return aux;
    }
    if (v > Base->n){
        Base->d = Criar(Base->d,v);
    }
    if (v < Base->n)
    {
        Base->e = Criar(Base->e,v);
    }
    return Base;
}
void PrintLevel(Tre *Base,int s){
    if(Base == NULL) return;
    Tre *F[s];
    int Inicio = 0, Fim = 0;
    F[Fim++] = Base;
    while (Inicio < Fim){
       Tre *Helper = F[Inicio++];
       printf("%d ",Helper->n);
       Tre *E = Helper->e;
       Tre *D = Helper->d;
       if(E!=NULL){
        F[Fim++] = E;
       }
       if (D!=NULL){
        F[Fim++] = D;
       }
    }
    printf("\n\n");
}
void Empty(Tre *Base){
    if(Base==NULL) return;
    Empty(Base->e);
    Empty(Base->d);
    free(Base);
}
int main(){
    int C,N,v;
    scanf(" %d",&C);
    for(int i=0;i<C;i++){
        Tre *Base = NULL;
        scanf(" %d",&N);
        for (int u = 0; u < N; u++){
            scanf(" %d",&v);
            Base = Criar(Base,v);
        }
        printf("case %d\n",i+1);
        PrintLevel(Base,N+1);
        Empty(Base);
    }
}