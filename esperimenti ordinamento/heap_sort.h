#ifndef HEAP_SORT_H
#define HEAP_SORT_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    int *H;
    int length;
    int heap_size;
} MaxHeap;

MaxHeap BuildMaxHeap(int *arr, int length, bool copy);
void MaxHeapify(MaxHeap *H, int i);
void HeapSort(int *arr, int p, int length);
void freeHeap(MaxHeap *heap);

#endif