#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include "graph.h"

int main() {
    FILE *in_file = fopen("input.txt", "r");
    int N, M; // num nodi e num. archi
    fscanf(in_file, "%d %d", &N, &M);

    int s, t; // nodo di partenza e traguardo
    fscanf(in_file, "%d %d", &s, &t);

    Graph G = createEmptyGraph(N);

    for (int i = 0; i < M; i++) {
        int u, v;
        long long w;
        fscanf(in_file, "%d %d %lld", &u, &v, &w);
        InsertEdge(&G, u, v, w);
    }

    fclose(in_file);

    Dijkstra(&G, s, t);
    FILE *out_file = fopen("output.txt", "w");
    fprintf(out_file, "%d", G.nodes[t].d);
    fclose(out_file);
    return 0;
} 