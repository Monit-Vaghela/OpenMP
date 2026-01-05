#include <stdio.h>
#include <omp.h>

int main() {
    int counter = 0;

    #pragma omp parallel num_threads(4)
    {
        int nthreads = omp_get_num_threads();
        int partial = 0;
        for(int i = omp_get_thread_num(); i < 100; i += nthreads){
            partial += i;
        }
        #pragma omp critical
        {
            counter += partial;
        }
    }

    printf("Final counter value = %d\n", counter);
    return 0;
}
