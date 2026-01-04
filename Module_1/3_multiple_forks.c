#include <stdio.h>
#include <omp.h>

int main(){
    printf("Sequential Workflow\n.\n.\n.\n");
    printf("Parallel workflow\n");
    omp_set_num_threads(4);
    #pragma omp parallel
    {
        printf("1. Hello from %d\n", omp_get_thread_num());
    }
    printf("Sequentianl Workflow\n.\n.\n.\n");
    printf("Parallel Workflow");

    omp_set_num_threads(6);
    #pragma omp parallel
    {
        printf("2. Hello from %d\n", omp_get_thread_num());
    }
    printf("Sequentianl Workflow\n.\n.\n.\n");
    return 0;
}