#include <omp.h>
#include <stdio.h>

int main(){
    // just parallel gets defualt number of threads
    // num_threads(x) defines how many threads we want
    #pragma omp parallel
    {
        int ID = omp_get_thread_num();
        printf("Hello(%d)", ID);
        printf(" World(%d)\n", ID);
    }
}