#include <stdlib.h>
#include <string.h>  // Per memcpy

// per eseguirlo in main.c devo tenere la struttura (int *arr, int p, int r)
void counting_sort(int *arr, int k, int length);
// counting sort quando non si sa realmente k, e quindi bisogna prima cercarlo con una ricerca lineare
void counting_sort_def(int *arr, int p, int length);
