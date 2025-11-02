#include "heap_sort.h"

// copy serve per specificare se serve copiare la memoria dell'array arr o meno
MaxHeap BuildMaxHeap(int *arr, int length, bool copy) {
    MaxHeap heap;
    heap.length = length;
    heap.heap_size = length;

    if (copy) {
        // creo un nuovo array distinto, in quanto arr potrebbe essere stato allocato su stack
        // e potrebbe quindi avere uno scope limitato nel corso dell'esecuzione
        int *H = (int*) malloc(sizeof(int) * length);
        memcpy(H, arr, sizeof(int) * length);
        heap.H = H;
    }
    else 
        heap.H = arr;
    
    for (int i = heap.length/2-1; i >= 0; i--)
        MaxHeapify(&heap, i);

    return heap;
}

static inline int Left(int i) { return 2*i + 1; }
static inline int Right(int i) { return 2*i + 2; }

void MaxHeapify(MaxHeap *heap, int i) {
    int *H = heap->H;
    int l = Left(i);
    int r = Right(i);
    int biggest = i;
    if (l < heap->heap_size && H[l] > H[i])
        biggest = l;
    if (r < heap->heap_size && H[r] > H[biggest])
        biggest = r;
    
    // SwapValue(H, i, biggest)
    // Evita di fare le operazioni se l'elemento più grande è già il parent
    if (biggest != i) {
        int tmp = H[i];
        H[i] = H[biggest];
        H[biggest] = tmp;
        MaxHeapify(heap, biggest);
    }
} 

void HeapSort(int *arr, int p, int length) {
    // dato che copy = false, BuildMapHeap opera direttamente su arr
    MaxHeap heap = BuildMaxHeap(arr, length, false);
    
    for (int i = heap.length-1; i >= 1; i--) {
        // SwapValue(H, i, 0)
        int tmp = arr[0];
        arr[0] = arr[i];
        arr[i] = tmp;

        heap.heap_size--;
        MaxHeapify(&heap, 0);
    }

}
