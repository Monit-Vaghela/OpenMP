#include <stdio.h>
#include <omp.h>

#define NUM_THREADS 4
#define ARR_SIZE 250000

int main(){
    static int a[ARR_SIZE];
    static int b[ARR_SIZE];
    static int c[ARR_SIZE];

    for(int i = 1; i <= ARR_SIZE; i++){
        a[i - 1] = i;
        b[ARR_SIZE - i] = i;
    }

    #pragma omp parallel num_threads(NUM_THREADS)
    {
        #pragma omp for
        for(int i = 0; i < ARR_SIZE; i++){
            c[i] = a[i] + b[i];
        }
    }

    printf("CALCULATED VALUE %d\n", c[0]);
    return 0;
}
