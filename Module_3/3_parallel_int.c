#include <stdio.h>
#include <omp.h>

#define NUM_THREADS 4
#define NUM_STEPS 100000

int main(){
    int nthreads;
    // no need for array for partial sum
    double sum = 0;

    double step = 1.0/(double)NUM_STEPS;

    omp_set_num_threads(NUM_THREADS);

    #pragma omp parallel
    {
        int tid, nthrds;
        double x, partial_sum = 0;
        tid = omp_get_thread_num();
        nthrds = omp_get_num_threads();

        // if tid is 0 then we set global nthreads to the 
        // number of threads present in this team
        if (tid == 0) nthreads = nthrds;

        // Calculating sum partially for this tid
        for(int i = tid; i < NUM_STEPS; i += nthrds){
            x = (i + 0.5) * step;
            partial_sum += 4.0 / (1.0 + x*x);
        }

        // Add the partial sum to actual sum
        #pragma omp atomic
            sum += partial_sum * step;
    }

    printf("RESULT is %f\n", sum);
}