/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Lucas Rodrigues Camargo Soares
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1557
Data        : 1/12/2026
Objetivo    : fazer uma matriz quadratica
Dificuldade : facil
Uso de IA   : tirando para saber como fazer potencias de 2 e de como eu iria fazer para deixar o prompt de acordo pq se não não tava aceitando
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int main() {
    int n;
    while (scanf("%d", &n) && n) {
        long long **matriz = malloc(n * sizeof(long long *)), maior = 1LL << (2 * n - 2);
        int largura = 0;
        for (; maior; maior /= 10) largura++;

        for (int i = 0; i < n; i++) {
            matriz[i] = malloc(n * sizeof(long long));
            for (int j = 0; j < n; j++) {
                matriz[i][j] = 1LL << (i + j);
                printf("%s%*lld", j ? " " : "", largura, matriz[i][j]);
            }
            printf("\n");
            free(matriz[i]);
        }
        printf("\n");
        free(matriz);
    }
    return 0;
}