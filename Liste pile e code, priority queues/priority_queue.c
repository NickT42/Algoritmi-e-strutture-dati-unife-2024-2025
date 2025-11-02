#include "priority_queue.h"

// funzione di utility che crea una istanza della struct MinHeap e ne inizializza gli attributi
static MinHeap createMinHeap(int *arr, int length, bool copy) {
    MinHeap heap;
    if (copy) {
        size_t arr_size = sizeof(int) * length;
        heap.arr = (int*) malloc(arr_size);
        memcpy(heap.arr, arr, arr_size);
    } else
        heap.arr = arr;
    
    heap.length = length;
    heap.heapsize = 0;
    return heap;
}

static inline int Parent(int i) { return (int) floor((i-1)/2); }
static inline int Left(int i) { return 2*i + 1; }
static inline int Right(int i) { return 2*i + 2; }

void MinHeapify(MinHeap *heap, int i) {
    if (i >= heap->heapsize) {
        fprintf(stderr, "Error: trying to apply MinHeapify on an element outside the heap itself!\n");
        exit(EXIT_FAILURE);
    }
    int *H = heap->arr;
    
    int l = Left(i);
    int r = Right(i);
    int smallest = i;
    if (l < heap->heapsize && H[l] < H[i])
        smallest = l;
    if (r < heap->heapsize && H[r] < H[smallest])
        smallest = r;
    
    // SwapValue(Q, i, smallest)
    if (i != smallest) {
        int tmp = H[i];
        H[i] = H[smallest];
        H[smallest] = tmp;

        MinHeapify(heap, smallest);
    }
}

// crea una min-heap dall'array arr. Se copy = true, arr viene copiato dinamicamente 
// nella struttura dati data come valore di ritorno della funzione
MinHeap BuildMinHeap(int *arr, int length, bool copy) {
    MinHeap heap = createMinHeap(arr, length, copy);
    heap.heapsize = length;

    for (int i = heap.heapsize/2-1; i >= 0; i--)
        MinHeapify(&heap, i);
    
    return heap;
}

HPriorityQueue createEmptyPriorityQueue(int size) {
    HPriorityQueue queue;
    int *arr = (int*) malloc(sizeof(int) * size);
    queue.heap = createMinHeap(arr, size, false);
    return queue;
}


void EnqueueP(HPriorityQueue *Q, int priority) {
    if (Q->heap.heapsize == Q->heap.length) {
        fprintf(stderr, "Overflow encountered during \"Enqueue\" call on a min-heap based priority queue!\n");
        exit(EXIT_FAILURE);
    }
    Q->heap.arr[Q->heap.heapsize] = INT_MAX;
    Q->heap.heapsize++;
    DecreaseKey(Q, Q->heap.heapsize-1, priority);
}

void DecreaseKey(HPriorityQueue *queue, int i, int priority) {
    if (i >= queue->heap.heapsize) {
        fprintf(stderr, "Error: DecreaseKey called on an element outside of the queue itself!\n");
        exit(EXIT_FAILURE);
    }
    int *Q = queue->heap.arr;
    if (priority > Q[i]) {
        fprintf(stderr, "Error: attemping to increase priority of node %d from %d to %d through \"DecreaseKey\"!\n", i, Q[i], priority);
        exit(EXIT_FAILURE);
    }

    Q[i] = priority;
    while (i > 0 && Q[Parent(i)] > Q[i]) {
        // SwapValue(Q, i, Parent(i))
        int tmp = Q[i];
        Q[i] = Q[Parent(i)];
        Q[Parent(i)] = tmp;

        i = Parent(i);
    }
}

int ExtractMin(HPriorityQueue *queue) {
    if (queue->heap.heapsize <= 0) {
        fprintf(stderr, "Error: trying to extract minimum from an empty priority queue!\n");
        exit(EXIT_FAILURE);
    }

    int *Q = queue->heap.arr;
    int min = Q[0];
    Q[0] = Q[queue->heap.heapsize-1];
    MinHeapify(&(queue->heap), 0);
    queue->heap.heapsize--;
    return min;
}


APriorityQueue createEmptyArrayPriorityQueue(int size) {
    APriorityQueue queue;
    queue.arr = (int*) malloc(sizeof(int) * size);
    queue.empty = (int*) calloc(size, sizeof(bool));
    queue.length = size;
    return queue;
}

// Enqueue in array based priority queue
void EnqueueAP(APriorityQueue *queue, int i, int priority) {
    if (i < 0 || i >= queue->length) {
        fprintf(stderr, "Error: index out of bounds encountered in Enqueue operation on an array based priority queue!\n");
        exit(EXIT_FAILURE);
    }
    queue->arr[i] = priority;
}

void DecreaseKeyAP(APriorityQueue *queue, int i, int priority) {
    if (queue->empty[i]) {
        fprintf(stderr, "Error: trying to modify the priority of an element that is not inside the queue itself!\n");
        exit(EXIT_FAILURE);
    }
    if (queue->arr[i] < priority) {
        fprintf(stderr, "Error: the specified priority is higher than the node's previous priority in an array-based priority queue!\n");
        exit(EXIT_FAILURE);
    }

    queue->arr[i] = priority;
}

int ExtractMinA(APriorityQueue *queue) {
    int curr_min_idx = -1;
    int curr_min_priority = INT_MAX;
    for (int i = 0; i < queue->length; i++) {
        if (queue->empty[i])
            continue;
        
        if (queue->arr[i] < curr_min_priority) {
            curr_min_idx = i;
            curr_min_priority = queue->arr[i];
        }
    }
    return curr_min_idx;
}

void freeMinHeap(MinHeap *min_heap) {
    free(min_heap->arr);
}

void freeArrayPriorityQueue(APriorityQueue *queue) {
    free(queue->arr);
}