#ifndef GRAPH_H
#define GRAPH_H

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "wlist.h"
#include "queue.h"

typedef enum {
    WHITE,
    GRAY,
    BLACK
} COLOR;

typedef struct Node {
    COLOR color; // per BreadthFirstSearch
    int d; // per BreadthFirstSearch
    int disc, f; // per DepthFirstSearch
    int p; // indice genitore, per algoritmi vari
} Node;

typedef struct {
    List *Adj;
    Node *nodes;
    int num_nodes;
} Graph;

Graph createEmptyGraph(int num_nodes, bool initialize);

void addEdge(Graph *G, int u, int v);
void addUndirectedEdge(Graph *G, int u, int v);

void addWeightedEdge(Graph *G, int u, int v, double w);
void addUndirectedWeightedEdge(Graph *G, int u, int v, double w);

void BreadthFirstSearch(Graph *G, int s);
void DepthFirstSearch(Graph *G, int s);

bool CycleDet(Graph *G);

#endif