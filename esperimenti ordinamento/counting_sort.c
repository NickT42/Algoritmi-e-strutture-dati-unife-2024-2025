#include "counting_sort.h"
#include <stdio.h>


void counting_sort(int *arr, int k, int n) {
    int k_tilda = k + 1;
    int *C = malloc(sizeof(int) * k_tilda);
    int *B = malloc(sizeof(int) * n);

    for (int i = 0; i < k_tilda; i++) 
        C[i] = 0;

    for (int j = 0; j < n; j++) 
        C[arr[j]]++;

    for (int i = 1; i < k_tilda; i++) 
        C[i] += C[i - 1];

    for (int j = n - 1; j >= 0; j--) {
        B[ C[arr[j]] - 1 ] = arr[j];
        C[arr[j]]--;
    }

    memcpy(arr, B, n * sizeof(int));
    free(C);
    free(B);
}

void counting_sort_def(int *arr, int p, int length) {
    // trova l'indice dell'elemento massimo
    int max_idx = 0;
    for (int i = 0; i < length; i++)
        if (arr[i] > arr[max_idx])
            max_idx = i;
    
    counting_sort(arr, arr[max_idx], length);
}
