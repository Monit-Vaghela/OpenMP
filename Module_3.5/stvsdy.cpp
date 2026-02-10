#include <cstdio>
#include <cstdlib>
#include <vector>
#include <omp.h>
#include <unistd.h>   // usleep
#include <ctime>

#define N 1000000000   // 1e9

void staticBetter(double* a, double* b, double* c) {
    /*
    In this function we are basically adding 2 arrays and putting there sum into array 3
    this is perfect for static as each operation in the iteration takes constant time O(1)

    hence you will see static is always better as no thread has to wait as each thread nearly finishes
    in equal amount of time. or equal amount of waiting time.
    */
    std::printf("\n=== staticBetter(): uniform work (array addition) ===\n");

    for (long i = 0; i < N; i++) {
        a[i] = i * 1.0;
        b[i] = i * 2.0;
    }

    int T = omp_get_max_threads();
    std::vector<double> work_time(T, 0.0);

    /* ---------------- STATIC ---------------- */
    double t0 = omp_get_wtime();

    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
        double w0 = omp_get_wtime();

        #pragma omp for schedule(static)
        for (long i = 0; i < N; i++) {
            c[i] = a[i] + b[i];
        }

        work_time[tid] += omp_get_wtime() - w0;
    }

    double t_static = omp_get_wtime() - t0;

    std::printf("Static time: %.3f s\n", t_static);
    for (int i = 0; i < T; i++) {
        std::printf("  Thread %d wait time: %.3f s\n",
                    i, t_static - work_time[i]);
    }

    /* ---------------- DYNAMIC ---------------- */
    std::fill(work_time.begin(), work_time.end(), 0.0);

    t0 = omp_get_wtime();

    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
        double w0 = omp_get_wtime();

        #pragma omp for schedule(dynamic, 1000)
        for (long i = 0; i < N; i++) {
            c[i] = a[i] + b[i];
        }

        work_time[tid] += omp_get_wtime() - w0;
    }

    double t_dynamic = omp_get_wtime() - t0;

    std::printf("Dynamic time: %.3f s\n", t_dynamic);
    for (int i = 0; i < T; i++) {
        std::printf("  Thread %d wait time: %.3f s\n",
                    i, t_dynamic - work_time[i]);
    }

    std::printf("Speedup (static / dynamic): %.2fx\n",
                t_dynamic / t_static);
}

void dynamicBetter() {
    /*
    this function works differntly in each iteration it randomly sleeps for some time
    duplicating differnce in time taken to do some work, hence here dynamic will be better

    as in dynamic threads does not have to wait for other threads to finish and they can pick 
    of the work from any the work queue whereas in static thread may end yp wating.
    */
    std::printf("\n=== dynamicBetter(): highly irregular work ===\n");

    const int ITERS = 100000;
    int T = omp_get_max_threads();
    std::vector<double> work_time(T, 0.0);

    /* ---------------- STATIC ---------------- */
    double t0 = omp_get_wtime();

    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
        double w0 = omp_get_wtime();

        #pragma omp for schedule(static)
        for (int i = 0; i < ITERS; i++) {

            // 10% of iterations are VERY expensive
            if (i % 10 == 0) {
                usleep(30000);   // 30 ms
            } else {
                usleep(1000);    // 1 ms
            }
        }

        work_time[tid] = omp_get_wtime() - w0;
    }

    double t_static = omp_get_wtime() - t0;

    std::printf("Static time: %.3f s\n", t_static);
    for (int i = 0; i < T; i++) {
        std::printf("  Thread %d idle time: %.3f s\n",
                    i, t_static - work_time[i]);
    }

    /* ---------------- DYNAMIC ---------------- */
    std::fill(work_time.begin(), work_time.end(), 0.0);
    t0 = omp_get_wtime();

    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
        double w0 = omp_get_wtime();

        #pragma omp for schedule(dynamic, 1)
        for (int i = 0; i < ITERS; i++) {

            if (i % 10 == 0) {
                usleep(30000);
            } else {
                usleep(1000);
            }
        }

        work_time[tid] = omp_get_wtime() - w0;
    }

    double t_dynamic = omp_get_wtime() - t0;

    std::printf("Dynamic time: %.3f s\n", t_dynamic);
    for (int i = 0; i < T; i++) {
        std::printf("  Thread %d idle time: %.3f s\n",
                    i, t_dynamic - work_time[i]);
    }

    std::printf("Speedup (dynamic / static): %.2fx\n",
                t_static / t_dynamic);
}

int main() {
    std::vector<double> a(N), b(N), c(N);

    staticBetter(a.data(), b.data(), c.data());
    dynamicBetter();

    return 0;
}
