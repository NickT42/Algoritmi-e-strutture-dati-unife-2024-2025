#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "insertion_sort.h"

void insertion_sort(int *arr, int start, int end) {
    for (int i = start+1; i < end; i++) {
        int val = arr[i];
        int j = i - 1;

        while (j >= 0 && val < arr[j]) {
            arr[j+1] = arr[j]; // nel mentre sposta tutti gli elementi
            j--;
        }

        arr[j+1] = val;
    }
} 