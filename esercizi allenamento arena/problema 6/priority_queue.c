#include "priority_queue.h"


static inline int Parent(int i) { return (i-1)/2; }
static inline int Left(int i) { return 2*i + 1; }
static inline int Right(int i) { return 2*i + 2; }

static inline void SwapValue(MinHeap *heap, int u, int v) {
    // Scambio priorità
    long long tmp = heap->arr[u];
    heap->arr[u] = heap->arr[v];
    heap->arr[v] = tmp;

    // Scambio vals
    int tmp1 = heap->vals[u];
    heap->vals[u] = heap->vals[v];
    heap->vals[v] = tmp1;

    // Aggiorna la mappatura pos
    heap->pos[heap->vals[u]] = u;
    heap->pos[heap->vals[v]] = v;
}

MinHeap CreateEmptyMinHeap(int size) {
    MinHeap heap;
    heap.size = size;
    heap.heapsize = -1;
    heap.arr = (long long*) malloc(sizeof(long long) * size);
    heap.vals = (int*) malloc(sizeof(int) * size);
    heap.pos = (int*) malloc(sizeof(int) * size);
    for (int i = 0; i < size; i++) heap.pos[i] = -1;
    return heap;
}

static void MinHeapify(MinHeap *heap, int i) {
    int l = Left(i);
    int r = Right(i);

    int smallest = i;
    if (l <= heap->heapsize && heap->arr[l] < heap->arr[i])
        smallest = l;
    if (r <= heap->heapsize && heap->arr[r] < heap->arr[smallest])
        smallest = r;
    
    if (smallest != i) {
        SwapValue(heap, i, smallest);
        MinHeapify(heap, smallest);
    }
}


void DecreaseKey(MinHeap *heap, int i, long long priority) {
    if (priority > heap->arr[i]) {
        fprintf(stderr, "Errore: DecreaseKey non può aumentare una chiave!\n");
        exit(EXIT_FAILURE);
    }
    heap->arr[i] = priority;
    while (i >= 0 && heap->arr[Parent(i)] > heap->arr[i]) {
        SwapValue(heap, i, Parent(i));
        i = Parent(i);
    }
}


PriorityQueue CreateEmptyPriorityQueue(int size) {
    MinHeap heap = CreateEmptyMinHeap(size);
    PriorityQueue queue;
    queue.heap = heap;
    return queue;
}

void Enqueue(PriorityQueue *Q, int val, long long priority) {
    if (Q->heap.heapsize + 1 == Q->heap.size) {
        fprintf(stderr, "Errore: overflow in Enqueue su priority queue!\n");
        exit(EXIT_FAILURE);
    }
    Q->heap.heapsize++;
    int i = Q->heap.heapsize;
    Q->heap.arr[i] = LLONG_MAX;
    Q->heap.vals[i] = val;
    Q->heap.pos[val] = i; // <-- aggiorna la posizione
    DecreaseKey(&Q->heap, i, priority);
}

int ExtractMin(PriorityQueue *Q) {
    if (Q->heap.heapsize == -1) {
        fprintf(stderr, "Errore: underflow in ExtractMin!\n");
        exit(EXIT_FAILURE);
    }

    int min = Q->heap.vals[0];
    Q->heap.pos[min] = -1; // rimuovi dalla mappatura

    Q->heap.vals[0] = Q->heap.vals[Q->heap.heapsize];
    Q->heap.arr[0] = Q->heap.arr[Q->heap.heapsize];
    Q->heap.pos[Q->heap.vals[0]] = 0; // aggiorna la posizione del nuovo root

    Q->heap.heapsize--;
    MinHeapify(&Q->heap, 0);
    return min;
}

void FreeMinHeap(MinHeap *heap) {
    free(heap->arr);
    free(heap->vals);
    free(heap->pos);
}

void FreePriorityQueue(PriorityQueue *Q) {
    FreeMinHeap(&(Q->heap));
}