#include "merge_sort.h"

void merge(int *arr, int p, int q, int r) {
    int n1 = q - p + 1; // fino a q incluso
    int n2 = r - q;
    int L[n1];
    int R[n2];
    for (int i = 0; i < n1; i++) L[i] = arr[p + i];
    for (int j = 0; j < n2; j++) R[j] = arr[q + j + 1];

    int i = 0, j = 0;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[p + i + j] = L[i];
            i++;
        } else {
            arr[p + i + j] = R[j];
            j++;
        }
    }
    
    // Copy remaining elements of L[]
    while (i < n1) {
        arr[p + i + j] = L[i];
        i++;
    }
    
    // Copy remaining elements of R[]
    while (j < n2) {
        arr[p + i + j] = R[j];
        j++;
    }
}

void merge_sort(int *arr, int p, int r) {
    if (p < r) {
        int q = (p+r)/2;
        merge_sort(arr, p, q);
        merge_sort(arr, q+1, r);
        merge(arr, p, q, r);
    }
}