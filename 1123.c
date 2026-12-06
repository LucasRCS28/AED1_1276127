/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Lucas Rodrigues Camargo Soares
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1123
Data        : 05/12/2026
Objetivo    :  Ajudar a fazer o Caminho
Dificuldade :  Dificil pra caralho
Uso de IA   :  apenas para verificar qualquer problema que restou e no final tinha errado no Dijkstra que a AI corrigio para mim
-------------------------------------------------------------------------- */
#include <stdlib.h>
#include <stdio.h>
#define INF 99999999
typedef struct Aresta {
    int DIS;
    int CS;
    struct Aresta *prox;
} Aresta;
typedef struct Grafo {
    int N;
    Aresta **adj;
} Grafo;
Grafo* CriarGrafo(int N) {
    Grafo *g = malloc(sizeof(Grafo));
    g->N = N;
    g->adj = calloc(N, sizeof(Aresta*));
    return g;
}
void AddAresta(Grafo *g, int u, int v, int CS) {
    Aresta *nova = malloc(sizeof(Aresta));
    nova->DIS = v;
    nova->CS = CS;
    nova->prox = g->adj[u];
    g->adj[u] = nova;
}
void LiberarGrafo(Grafo *g) {
    for (int i = 0; i < g->N; i++) {
        Aresta *atual = g->adj[i];
        while (atual != NULL) {
            Aresta *temp = atual;
            atual = atual->prox;
            free(temp);
        }
    }
    free(g->adj);
    free(g);
}
int Dijkstra(Grafo *g, int origem, int DIS) {
    int *dist = malloc(g->N * sizeof(int));
    int *visitado = calloc(g->N, sizeof(int));
    for (int i = 0; i < g->N; i++) {
        dist[i] = INF;
    }
    dist[origem] = 0;
    for (int passo = 0; passo < g->N; passo++) {
        int u = -1;
        int menor = INF;
        for (int i = 0; i < g->N; i++) {
            if (!visitado[i] && dist[i] < menor) {
                menor = dist[i];
                u = i;
            }
        }
        if (u == -1 || u == DIS) break;
        visitado[u] = 1;
        for (Aresta *a = g->adj[u]; a != NULL; a = a->prox) {
            int v = a->DIS;
            if (!visitado[v] && dist[u] + a->CS < dist[v]) {
                dist[v] = dist[u] + a->CS;
            }
        }
    }
    int resposta = dist[DIS];
    free(dist);
    free(visitado);
    return resposta;
}
int main() {
    int N, M, C, K;
    while (scanf("%d %d %d %d", &N, &M, &C, &K) == 4 && (N != 0 || M != 0 || C != 0 || K != 0)) {
        Grafo *g = CriarGrafo(N);
        for (int i = 0; i < M; i++) {
            int U, V, P;
            scanf("%d %d %d", &U, &V, &P);
            if (U >= C && V >= C) {
                AddAresta(g, U, V, P);
                AddAresta(g, V, U, P);
            } else if (U >= C && V < C) {
                AddAresta(g, U, V, P);
            } else if (V >= C && U < C) {
                AddAresta(g, V, U, P);
            } else {
                if (U - V == 1) {
                    AddAresta(g, V, U, P);
                } else if (V - U == 1) {
                    AddAresta(g, U, V, P);
                }
            }
        }
        printf("%d\n", Dijkstra(g, K, C - 1));
        LiberarGrafo(g);
    }
    return 0;
}