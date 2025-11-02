#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>

typedef struct {
    long long *arr; // array di priorità
    int *vals;      // array di valori (indici dei nodi)
    int *pos;       // mappatura: dato il nodo, posizione nella heap
    int size;
    int heapsize;
} MinHeap;

typedef struct {
    MinHeap heap;
} PriorityQueue; // Esiste più che altro per rendere il codice più leggibile


MinHeap CreateEmptyMinHeap(int size);
void DecreaseKey(MinHeap *heap, int i, long long priority);

PriorityQueue CreateEmptyPriorityQueue(int size);
int ExtractMin(PriorityQueue *Q);
void Enqueue(PriorityQueue *Q, int val, long long priority);
void FreeMinHeap(MinHeap *heap);

static inline bool isEmpty(PriorityQueue *Q) { return Q->heap.heapsize == -1; }

void FreePriorityQueue(PriorityQueue *Q);

#endif