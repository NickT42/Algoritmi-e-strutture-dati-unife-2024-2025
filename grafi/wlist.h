#ifndef WLIST_H
#define WLIST_H

#include <stdlib.h>
#include <stdio.h>

// Adjacency list edge
typedef struct adj_node {
    int val;
    double weight;
    struct adj_node *next, *prev;
} AdjEdge;

typedef struct {
    AdjEdge *head, *tail;
    int numel;
} List;

List createEmptyList();
List createListFromElement(int val);
List createListFromElementWithWeight(int val, double weight);

void ListInsert(List *list, int val);
void ListInsertWithWeight(List *list, int val, double weight);

void ListDeleteByNode(List *list, AdjEdge *node);
void ListDeleteByValue(List *list, int val);

AdjEdge* ListSearch(List *list, int val);

void ListPrint(List *list);
void freeList(List *list);

#endif