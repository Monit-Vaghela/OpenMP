#include <stdio.h>
#include <omp.h>

#define NUM_THREADS 4
#define NUM_STEPS 10000000
#define PAD 8


void parallel(){
    int nthreads;
    double sum[NUM_THREADS][PAD];  

    for(int j = 0; j < NUM_THREADS; j++){
        sum[j][0] = 0.0;
    }

    double step = 1.0 / (double) NUM_STEPS;

    omp_set_num_threads(NUM_THREADS);

    #pragma omp parallel
    {
        int tid, nthrds;
        double x;

        tid = omp_get_thread_num();
        nthrds = omp_get_num_threads();

        if (tid == 0)
            nthreads = nthrds;

        for(int i = tid; i < NUM_STEPS; i += nthrds){
            x = (i + 0.5) * step;
            sum[tid][0] += 4.0 / (1.0 + x*x);
        }
    }

    double result = 0.0;
    for(int i = 0; i < nthreads; i++){
        result += sum[i][0] * step;
    }
}

void serial(){
    double step = 1.0 / (double) NUM_STEPS;
    double x, sum = 0.0;

    for(int i = 0; i < NUM_STEPS; i++){
        x = (i + 0.5) * step;
        sum += 4.0 / (1.0 + x*x);
    }
}

int main(){
    double start = omp_get_wtime();
    serial();
    double end = omp_get_wtime();
    printf("Serial took   %f sec\n", end - start);

    start = omp_get_wtime();
    parallel();
    end = omp_get_wtime();
    printf("Parallel took %f sec\n", end - start);
}
