#include <stdio.h>
#include <omp.h>

#define N 8

int big_calc1(int id) {
    return id * id;   // dummy heavy computation
}

int big_calc2(int id, int *A) {
    int sum = 0;
    for (int i = 0; i < N; i++)
        sum += A[i];
    return sum + id;
}

int main() {
    int A[N], B[N];

    #pragma omp parallel num_threads(N)
    {
        int id = omp_get_thread_num();

        A[id] = big_calc1(id);

        #pragma omp barrier   // wait until all A[] are computed

        B[id] = big_calc2(id, A);
    }

    printf("A array:\n");
    for (int i = 0; i < N; i++)
        printf("A[%d] = %d\n", i, A[i]);

    printf("\nB array:\n");
    for (int i = 0; i < N; i++)
        printf("B[%d] = %d\n", i, B[i]);

    return 0;
}
