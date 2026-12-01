/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Lucas Rodrigues Camargo Soares
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 1/12/2026
Objetivo    : substituir algums numero no vetor
Dificuldade : facil
Uso de IA   : nenhum facil pra caramba
-------------------------------------------------------------------------- */
#include <stdlib.h>
#include <stdio.h>
int main(){
    int *p = malloc(sizeof(int)*10);
    for (int i = 0; i < 10; i++)
    {
        scanf(" %d",&p[i]);
        if(p[i]<1) p[i] = 1;
    }
    for (int i = 0; i < 10; i++)
    {
        printf("X[%d] = %d\n",i,p[i]);
    }
    free(p);
}