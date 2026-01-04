#include <stdio.h>
#include <omp.h>

#define NUM_THREADS 4
#define NUM_STEPS 100000

int main(){
    int nthreads;
    double sum[NUM_THREADS];

    for(int j = 0; j < NUM_THREADS; j+=1){
        sum[j] = 0.0;
    }

    double step = 1.0/(double)NUM_STEPS;

    omp_set_num_threads(NUM_THREADS);

    #pragma omp parallel
    {
        int tid, nthrds;
        double x;
        tid = omp_get_thread_num();
        nthrds = omp_get_num_threads();

        // if tid is 0 then we set global nthreads to the 
        // number of threads present in this team
        if (tid == 0) nthreads = nthrds;

        // Calculating sum partially for this tid
        for(int i = tid; i < NUM_STEPS; i += nthrds){
            x = (i + 0.5) * step;
            sum[tid] += 4.0 / (1.0 + x*x);
        }
    }
    // Finalizing Sum
    double result = 0;
    for(int i = 0; i < nthreads; i++){
        result += sum[i] * step;
    }
    printf("RESULT is %f\n", result);
}