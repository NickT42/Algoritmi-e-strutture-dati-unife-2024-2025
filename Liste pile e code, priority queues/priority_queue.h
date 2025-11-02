#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

typedef struct {
    int *arr;
    int length;
    int heapsize;
} MinHeap;

// Min-heap based priority queue
typedef struct {
    MinHeap heap;
} HPriorityQueue;

// Array based priority queue
typedef struct {
    int *arr;
    bool *empty;
    int length;
} APriorityQueue;

// funzioni per MinHeap

void MinHeapify(MinHeap *Q, int i);
MinHeap BuildMinHeap(int *arr, int length, bool copy);
void freeMinHeap(MinHeap *min_heap);

// Funzioni per Min-heap Priority queue

HPriorityQueue createEmptyPriorityQueue(int size);
void EnqueueP(HPriorityQueue *Q, int priority);
void DecreaseKey(HPriorityQueue *Q, int i, int priority);
int ExtractMin(HPriorityQueue *Q);

// Funzioni per array based priority queue

APriorityQueue createEmptyArrayPriorityQueue(int size);

// Enqueue in array based priority queue
void EnqueueAP(APriorityQueue *queue, int i, int priority);
void DecreaseKeyAP(APriorityQueue *queue, int i, int priority);
int ExtractMinA(APriorityQueue *queue);
void freeArrayPriorityQueue(APriorityQueue *queue);

#endif