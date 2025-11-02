#include "queue.h"

AQueue* createAQueue(int size) {
    AQueue *queue = (AQueue*) malloc(sizeof(AQueue));
    queue->arr = (int*) calloc(size, sizeof(int));
    queue->head = 0;
    queue->tail = 0;
    queue->dim = 0;
    queue->size = size;
    return queue;
}

void Enqueue(AQueue *Q, int x) {
    if (Q->dim == Q->size) {
        fprintf(stderr, "Errore: overflow avvenuto alla chiamta di Enqueue su una lista (basata su array)\n");
        exit(EXIT_FAILURE);
    }
    Q->arr[Q->tail] = x;
    Q->tail = (Q->tail+1) % Q->size;
    Q->dim++;
}

int Dequeue(AQueue *Q) {
    if (Q->dim == 0) {
        fprintf(stderr, "Errore: dequeue è stata chiamata su una lista vuota (basata su array)\n");
        exit(EXIT_FAILURE);
    }
    int x = Q->arr[Q->head];
    Q->head = (Q->head + 1) % Q->size;
    Q->dim--;
    return x;
}

void freeQueue(AQueue *Q) {
    free(Q->arr);
    free(Q);
}


LQueue* createLQueue() {
    LQueue *queue = (LQueue*) malloc(sizeof(LQueue));
    queue->list = createList();
    return queue;
}

void EnqueueL(LQueue *Q, int x) {
    ListInsert(Q->list, x);
}


static inline bool isListEmpty(List *list) {
    return list->numel == 0;
}

int DequeueL(LQueue *Q) {
    if (isListEmpty(Q->list)) {
        fprintf(stderr, "Errore: stack underflow in DequeueL, si sta provando ad estrarre un elemento da una coda vuota!\n");
        exit(EXIT_FAILURE);
    }
    
    ListNode *tail = Q->list->tail;
    int val = tail->val;
    ListDelete(Q->list, tail);
    return val;
}

void freeQueueL(LQueue *Q) {
    freeList(Q->list);
}