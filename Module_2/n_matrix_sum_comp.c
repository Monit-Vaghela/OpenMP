#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>

#define NUM_THREADS 4
#define SIZE 100000000

void fill_random(int *arr, int size){
    for(int i = 0; i < size; i++){
        arr[i] = rand();
    }
}

int add(int *arr, int size){
    int sum = 0;
    for(int i = 0; i < size; i++){
        sum += arr[i];
    } 
    return sum;
}

int main(){
    int *arr = malloc(SIZE * sizeof(int));  
    if (!arr) {
        printf("Memory allocation failed\n");
        return 1;
    }

    srand(time(NULL));
    fill_random(arr, SIZE);

    int chunk_size = SIZE / NUM_THREADS;
    int sum_arr[NUM_THREADS];

    double start = omp_get_wtime();
    int ser_sum = add(arr, SIZE);
    double end = omp_get_wtime();

    printf("Time taken by serial algo %f and sum is %d\n",
           end - start, ser_sum);

    start = omp_get_wtime();

    #pragma omp parallel num_threads(NUM_THREADS)
    {
        int tid = omp_get_thread_num();

        int *chunk_start = arr + tid * chunk_size;
        int *chunk_end = (tid == NUM_THREADS - 1)
                         ? arr + SIZE
                         : chunk_start + chunk_size;

        int size = chunk_end - chunk_start;
        sum_arr[tid] = add(chunk_start, size);
    }

    int par_sum = 0;
    for(int i = 0; i < NUM_THREADS; i++){
        par_sum += sum_arr[i];
    }

    end = omp_get_wtime();

    printf("Parallel: time = %f, sum = %d\n",
           end - start, par_sum);

    free(arr);  
    return 0;
}
