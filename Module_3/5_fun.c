#include <omp.h>
#include <stdio.h>

#define N 50
#define NUM_THREADS 8

typedef struct {
    int tid;

    int iter1[N]; int cnt1;
    int iter2[N]; int cnt2;
    int iter3[N]; int cnt3;
    int iter4[N]; int cnt4;
} thread_info;

int main() {
    int a[N];
    for (int i = 0; i < N; i++) a[i] = 0;

    thread_info info[NUM_THREADS];

    // initialize thread info
    for (int t = 0; t < NUM_THREADS; t++) {
        info[t].tid = t;
        info[t].cnt1 = info[t].cnt2 = info[t].cnt3 = info[t].cnt4 = 0;
    }

    #pragma omp parallel num_threads(NUM_THREADS)
    {
        int tid = omp_get_thread_num();

        #pragma omp for schedule(dynamic)
        for (int i = 0; i < N; i++) {
            a[i]++;
            info[tid].iter1[info[tid].cnt1++] = i;
        }

        #pragma omp for schedule(dynamic)
        for (int i = 0; i < N; i++) {
            a[i]++;
            info[tid].iter2[info[tid].cnt2++] = i;
        }
    }

    #pragma omp parallel num_threads(NUM_THREADS)
    {
        int tid = omp_get_thread_num();

        #pragma omp for schedule(dynamic)
        for (int i = 0; i < N; i++) {
            a[i]++;
            info[tid].iter3[info[tid].cnt3++] = i;
        }

        #pragma omp for schedule(dynamic)
        for (int i = 0; i < N; i++) {
            a[i]++;
            info[tid].iter4[info[tid].cnt4++] = i;
        }
    }

    /* ---- Pretty printing ---- */
    for (int t = 0; t < NUM_THREADS; t++) {
        printf("Thread %d | [1]: ", t);
        for (int i = 0; i < info[t].cnt1; i++) printf("%d ", info[t].iter1[i]);

        printf("| [2]: ");
        for (int i = 0; i < info[t].cnt2; i++) printf("%d ", info[t].iter2[i]);

        printf("| [3]: ");
        for (int i = 0; i < info[t].cnt3; i++) printf("%d ", info[t].iter3[i]);

        printf("| [4]: ");
        for (int i = 0; i < info[t].cnt4; i++) printf("%d ", info[t].iter4[i]);

        printf("\n");
    }

    return 0;
}
