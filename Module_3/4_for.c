#include <stdio.h>
#include <omp.h>

#define NUM_THREADS 4
#define ARR_SIZE 10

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
            int ID = omp_get_thread_num();
            printf("Thread Id -> %d is running index %d\n", ID, i);
            c[i] = a[i] + b[i];
        }
    }

    printf("CALCULATED VALUE %d\n", c[0]);
    return 0;
}
