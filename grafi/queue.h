#ifndef QUEUE_H
#define QUEUE_H

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "wlist.h"

typedef struct {
    List list;
} Queue;

bool isEmpty(Queue *Q);
Queue createEmptyQueue();
void Enqueue(Queue *Q, int val);
int Dequeue(Queue *Q);
void freeQueue(Queue *Q);


#endif