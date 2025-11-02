#ifndef GRAPH_H
#define GRAPH_H

#include <stdbool.h>
#include "list.h"
#include "priority_queue.h"

typedef struct {
    long long d;
    bool visited;
    int parent;
} Node;

typedef struct {
    Node *nodes;
    List *Adj;
    int num_nodes;
} Graph;

Graph createEmptyGraph(int num_nodes);
void InsertEdge(Graph *G, int u, int v, long long weight);
void Dijkstra(Graph *G, int s, int t);
void FreeGraph(Graph *G);

#endif