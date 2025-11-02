#include "quick_sort.h"

// ------------------------------- VERSIONE STANDARD -------------------------------
// voglio poter chiamare Partition(arr, 0, arr_len), quindi r sarà escluso
int partition(int* arr, int p, int r) {
    int pivot = arr[r-1];

    int i = p-1;
    for (int j = p; j < r-1; j++) { // r-1 è il pivot
        if (arr[j] <= pivot) {
            i++;

            // Swap (i, j)
            int tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
        }
    }

    int tmp = arr[i+1];
    arr[i+1] = pivot;
    arr[r-1] = tmp;
    return i+1;
}

void quick_sort(int *arr, int p, int r) {
    if (p >= r)
        return;
    
    int q = partition(arr, p, r);
    quick_sort(arr, p, q); // q è già escluso data la struttura di Partition
    quick_sort(arr, q+1, r);
}
// ------------------------------- FINE VERSIONI STANDARD -------------------------------

// ------------------------------- VERSIONE RANDOMIZED -------------------------------
int randomized_partition(int* arr, int p, int r) {
    int pivot_idx = p + rand() % (r - p); // intero in [p, r)
    int pivot = arr[pivot_idx];

    int tmp = arr[r-1];
    arr[r-1] = pivot;
    arr[pivot_idx] = tmp;

    int i = p-1;
    for (int j = p; j < r-1; j++) { // r-1 è il pivot
        if (arr[j] <= pivot) {
            i++;

            // Swap (i, j)
            tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
        }
    }

    tmp = arr[i+1];
    arr[i+1] = pivot;
    arr[r-1] = tmp;
    return i+1;
}

void randomized_quick_sort(int *arr, int p, int r) {
    if (p >= r)
        return;
    
    int q = randomized_partition(arr, p, r);
    randomized_quick_sort(arr, p, q); // q è già escluso data la struttura di Partition
    randomized_quick_sort(arr, q+1, r);
}
// ------------------------------- FINE VERSIONE RANDOMIZED -------------------------------


// ------------------------------- TEST -------------------------------
/*
// Main per testare se Partition funziona
int main() {
    int a[] = { 3,4,5,2,7,9,3 };

    int len = sizeof(a)/sizeof(a[0]);
    int q = partition(a, 0, len);
    
    for (int i = 0; i < len; i++)
        printf("%d ", a[i]);

    printf("\n\nq = %d\nPivot (arr[%d]) = %d", q, q, a[q]);
    return 0;
}*/

/*
// Main per testare se quicksort funziona
#include <stdlib.h>
int main() {
    srand(time(NULL));

    const int length = 15;
    int arr[length];
    printf("Array prima di quicksort:\n");
    for (int i = 0; i < 15; i++) {
        arr[i] = rand() % 100;
        printf("%d ", arr[i]);
    }

    quick_sort(arr, 0, length);
    
    printf("\n\nArray dopo quicksort:\n");
    for (int i = 0; i < length; i++)
        printf("%d ", arr[i]);

    return 0;
}*/

/*
// Main per testare se randomized quicksort funziona
#include <stdlib.h>
int main() {
    srand(time(NULL));

    const int length = 15;
    int arr[length];
    printf("Array prima di randomized quicksort:\n");
    for (int i = 0; i < 15; i++) {
        arr[i] = rand() % 100;
        printf("%d ", arr[i]);
    }

    randomized_quick_sort(arr, 0, length);
    
    printf("\n\nArray dopo randomized quicksort:\n");
    for (int i = 0; i < length; i++)
        printf("%d ", arr[i]);

    return 0;
}*/