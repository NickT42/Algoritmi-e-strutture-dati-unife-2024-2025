import matplotlib.pyplot as plt

def load_from_file(filename):
    lines_merge = []
    with open(filename, "r") as f:
        lines_merge = f.readlines()

    merge_sort_keys = [line.split(':')[0] for line in lines_merge[:4]]
    merge_sort_vals = [int(line.split(':')[1].replace('\n', '')) for line in lines_merge[:4]]
    time_vals = [float(line.replace("\n", "")) * 1000 for line in lines_merge[4:]]
    alg_metadata = dict(zip(merge_sort_keys, merge_sort_vals))
    return alg_metadata, time_vals

quicksort_metadata, quicksort_time_vals = load_from_file("results_quicksort.txt")
mergesort_metadata, mergesort_time_vals = load_from_file("results_mergesort.txt")
insertionsort_metadata, insertionsort_time_vals = load_from_file("results_insertionsort.txt")
rand_quicksort_metadata, rand_quicksort_time_vals = load_from_file("results_randomized_quicksort.txt")
countingsort_metadata, countingsort_time_vals = load_from_file("results_randomized_quicksort.txt")
heapsort_metadata, heapsort_time_vals = load_from_file("results_heapsort.txt")

plt.xlabel("n")
plt.ylabel("t (ms) medio per ordinamento")

plt.plot([x for x in range(mergesort_metadata['min_size'], mergesort_metadata['max_size']+1, mergesort_metadata['step'])], 
         insertionsort_time_vals, 
         label=f"Insertion sort ({mergesort_metadata['repetitions']} repetitions)")

plt.plot([x for x in range(insertionsort_metadata['min_size'], insertionsort_metadata['max_size']+1, insertionsort_metadata['step'])], 
         mergesort_time_vals, 
         label=f"Merge sort ({mergesort_metadata['repetitions']} repetitions)")

plt.plot([x for x in range(quicksort_metadata['min_size'], quicksort_metadata['max_size']+1, quicksort_metadata['step'])], 
         quicksort_time_vals, 
         label=f"Quick sort ({quicksort_metadata['repetitions']} repetitions)")

plt.plot([x for x in range(rand_quicksort_metadata['min_size'], rand_quicksort_metadata['max_size']+1, rand_quicksort_metadata['step'])], 
         rand_quicksort_time_vals, 
         label=f"Randomized Quick sort ({rand_quicksort_metadata['repetitions']} repetitions)")


plt.plot([x for x in range(countingsort_metadata['min_size'], countingsort_metadata['max_size']+1, countingsort_metadata['step'])], 
         countingsort_time_vals, 
         label=f"Counting sort ({countingsort_metadata['repetitions']} repetitions)")

plt.plot([x for x in range(heapsort_metadata['min_size'], heapsort_metadata['max_size']+1, heapsort_metadata['step'])], 
         heapsort_time_vals, 
         label=f"Heap sort ({heapsort_metadata['repetitions']} repetitions)")
plt.legend()
plt.show()