#ifndef LIST_H
#define LIST_H

#include <stdlib.h>
#include <stdio.h>

// Nodo per liste di adiacenza
typedef struct adj_edge {
    long weight;
    int v;
    struct adj_edge *prev, *next;
} AdjEdge;

typedef struct {
    AdjEdge *head;
    int num_el;
} List;

List createEmptyList();
void ListInsert(List *list, int v, long weight);
void ListDeleteByNode(List *list, AdjEdge *node);
void ListDeleteByValue(List *list, int v);
AdjEdge* ListSearch(List *list, int v);

void ListPrint(List *list);
void ListFree(List *list);

#endif