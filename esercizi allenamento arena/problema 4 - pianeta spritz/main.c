#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

int compare(const void* a, const void* b) {
    uint_fast64_t ua = *(const uint_fast64_t*)a;
    uint_fast64_t ub = *(const uint_fast64_t*)b;
    if (ua < ub) return -1;
    if (ua > ub) return 1;
    return 0;
}

unsigned int count_smaller_sorted(uint_fast64_t *arr, int numel, uint_fast64_t val) {
    unsigned int low = 0, high = numel;

    while (low < high) {
        unsigned int mid = low + (high - low) / 2;
        if (arr[mid] <= val)
            low = mid + 1;
        else
            high = mid;
    }

    return low;
}

int main() {
    FILE *in_file = fopen("input.txt", "r");
    FILE *out_file = fopen("output.txt", "w");

    if (!in_file) {
        perror("Error opening input file");
        return 1;
    }
    if (!out_file) {
        perror("Error opening output file");
        fclose(in_file);
        return 1;
    }

    int N, Q;
    fscanf(in_file, "%d %d", &N, &Q);

    uint_fast64_t *dists = malloc(N * sizeof(uint_fast64_t));
    if (!dists) {
        perror("Memory allocation failed");
        fclose(in_file);
        fclose(out_file);
        return 1;
    }

    for (int i = 0; i < N; i++) {
        int_fast64_t x, y, z;
        fscanf(in_file, "%" SCNdFAST64 " %" SCNdFAST64 " %" SCNdFAST64, &x, &y, &z);

        /*
        __int128 xx = (__int128)x * x;
        __int128 yy = (__int128)y * y;
        __int128 zz = (__int128)z * z;
        dists[i] = (uint_fast64_t)(xx + yy + zz); */

        dists[i] = (uint_fast64_t)(x * x) + (uint_fast64_t)(y * y) + (uint_fast64_t)(z * z);
    }

    qsort(dists, N, sizeof(uint_fast64_t), compare);

    for (int i = 0; i < Q; i++) {
        uint_fast64_t r;
        fscanf(in_file, "%" SCNuFAST64, &r);
        unsigned int num_smaller = count_smaller_sorted(dists, N, r * r);
        fprintf(out_file, "%d\n", num_smaller);
    }

    free(dists);
    fclose(in_file);
    fclose(out_file);
    return 0;
}
