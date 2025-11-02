#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "insertion_sort.h"
#include "merge_sort.h"
#include "quick_sort.h"
#include "counting_sort.h"
#include "heap_sort.h"

struct configuration {
    size_t min_size, max_size;
    int step, repetitions, seed;
};

typedef void (*algo_ptr)(int*, int, int);

void run_experiments(struct configuration config, algo_ptr sorting_algo_ptr, char *out_filename);

struct configuration init_configuration() {
    struct configuration configs;

    configs.min_size = 10;
    configs.max_size = 1000;
    configs.step = 10;
    configs.repetitions = 500;
    //configs.seed = 362372;
    configs.seed = rand()%1000000;

    return configs;
}

int main(void) {
    srand(time(NULL));
    run_experiments(init_configuration(), insertion_sort, "results_insertionsort.txt");
    run_experiments(init_configuration(), merge_sort, "results_mergesort.txt");
    run_experiments(init_configuration(), quick_sort, "results_quicksort.txt");
    run_experiments(init_configuration(), randomized_quick_sort, "results_randomized_quicksort.txt");
    run_experiments(init_configuration(), counting_sort_def, "results_countingsort.txt");
    run_experiments(init_configuration(), HeapSort, "results_heapsort.txt");
    return 0;
}

double run(size_t size, int repetitions, algo_ptr sorting_algorithm) {
    double time_tot = 0;
    for (int i = 0; i < repetitions; i++) {
        int arr[size];
        for (int j = 0; j < size; j++)
            arr[j] = rand();

        int arr_orig[size];
        memcpy(arr_orig, arr, size * sizeof(int));

        clock_t start = clock();
        
        // esegui l'algoritmo di ordinamento su arr        
        sorting_algorithm(arr, 0, size);

        clock_t end = clock();
        double run_time_secs = (end - start) / (double) CLOCKS_PER_SEC;
        time_tot += run_time_secs;

        // controlla che l'ordinamento sia avvenuto correttamente
        for (int j = 0; j < size-1; j++) {
            if (arr[j] > arr[j+1]) { 
                fprintf(stderr, "ERRORE: Array non ordinato correttamente!\n");
                for (int k = 0; k < size; k++)
                    printf("%d ", arr_orig[k]);
                exit(1);
            }
        }
    }

    return time_tot / repetitions;
}


void run_experiments(struct configuration config, algo_ptr sorting_algo_ptr, char *out_filename) {
    FILE *results_file = fopen(out_filename, "w");

    // scrivi i dati di debug così da poterli caricare dal file python per i grafici
    fprintf(results_file, "min_size:%d\nmax_size:%d\nstep:%d\nrepetitions: %d\n", config.min_size, config.max_size, config.step, config.repetitions);

    for (size_t size = config.min_size; size <= config.max_size; size += config.step) {
        srand(config.seed);
        double time = run(size, config.repetitions, sorting_algo_ptr);
        printf("Tempo impiegato per %d iterazioni: %f ms\n", size, time);
        fprintf(results_file, "%f\n", time);
        config.seed++;
    }

    fclose(results_file);
}