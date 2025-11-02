#ifndef QUEUE_H
#define QUEUE_H

#include <stdlib.h>
#include <stdio.h>
#include "list.h"

// Queue basata su array
typedef struct {
    int *arr;
    int head, tail, dim;
    int size;
} AQueue;

// Queue basata su list
typedef struct {
    List *list;    
} LQueue;

AQueue* createAQueue(int size);
void EnqueueA(AQueue *Q, int x);
int DequeueA(AQueue *Q);
void freeQueueA(AQueue *Q);

LQueue* createLQueue();
void EnqueueL(LQueue *Q, int x);
int DequeueL(LQueue *Q);
void freeQueueL(LQueue *Q);

#endif