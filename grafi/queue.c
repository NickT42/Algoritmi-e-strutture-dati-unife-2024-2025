#include "queue.h"

bool isEmpty(Queue *Q) {
    return Q->list.numel == 0;
}

Queue createEmptyQueue() {
    Queue queue;
    queue.list = createEmptyList();
    return queue;
}

void Enqueue(Queue *Q, int val) {
    ListInsert(&Q->list, val);
}

int Dequeue(Queue *Q) {
    if (Q->list.numel == 0) {
        fprintf(stderr, "Errore: underflow nell'estrazione da coda Dequeue!");
        exit(EXIT_FAILURE);
    }
    int val = Q->list.tail->val;
    ListDeleteByNode(&Q->list, Q->list.tail);
    return val;
}

void freeQueue(Queue *Q) {
    freeList(&Q->list);
}