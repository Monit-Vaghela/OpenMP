#include <iostream>
#include <vector>
#include <omp.h>
#include <fstream>

using namespace std;

void writeCSV(
    const string& filename,
    int threads,
    long long chunkSize,
    double timeSeq,
    double timePar,
    double speedup
) {
    static bool headerWritten = false;
    ofstream file(filename, ios::app);

    if (!headerWritten) {
        file << "Threads,ChunkSize,TimeSequential,TimeParallel,Speedup\n";
        headerWritten = true;
    }

    file << threads << ","
         << chunkSize << ","
         << timeSeq << ","
         << timePar << ","
         << speedup << "\n";

    file.close();
}

int main() {
    const long long n = 100000000;
    vector<int> a(n, 1);
    {
        ofstream file("speedup.csv", ios::trunc);
        file.close();
    }
    // ================= SEQUENTIAL =================
    long long sumSeq = 0;
    double startSeq = omp_get_wtime();
    for (long long i = 0; i < n; i++) {
        sumSeq += a[i];
    }
    double timeSeq = omp_get_wtime() - startSeq;

    int threadCounts[] = {1, 2, 4, 6, 8, 10, 12};

    // ================= THREADS × CHUNK SIZE SWEEP =================
    for (int t : threadCounts) {
        int step = 100;
        // ---------- Phase 1: slow growth (0% → 40%) ----------
        for (long long chunkSize = 1;
             chunkSize <= 0.4 * n;
             chunkSize += step) {
            step = step * 1.3;
            long long sumPar = 0;
            double startPar = omp_get_wtime();

            #pragma omp parallel num_threads(t)
            {
                long long localSum = 0;

                #pragma omp for schedule(static, chunkSize)
                for (long long i = 0; i < n; i++) {
                    localSum += a[i];
                }

                #pragma omp atomic
                sumPar += localSum;
            }

            double timePar = omp_get_wtime() - startPar;
            writeCSV("speedup.csv", t, chunkSize,
                     timeSeq, timePar, timeSeq / timePar);
        }
        step = (n / 8);
        // ---------- Phase 2: faster growth (40% → 75%) ----------
        for (long long chunkSize = 0.4 * n;
             chunkSize <= 0.75 * n;
             chunkSize += step) {

            long long sumPar = 0;
            double startPar = omp_get_wtime();

            #pragma omp parallel num_threads(t)
            {
                long long localSum = 0;

                #pragma omp for schedule(static, chunkSize)
                for (long long i = 0; i < n; i++) {
                    localSum += a[i];
                }

                #pragma omp atomic
                sumPar += localSum;
            }

            double timePar = omp_get_wtime() - startPar;
            writeCSV("speedup.csv", t, chunkSize,
                     timeSeq, timePar, timeSeq / timePar);
        }

        step = (n / 10);
        // ---------- Phase 3: slow growth again (75% → 100%) ----------
        for (long long chunkSize = 0.75 * n;
             chunkSize <= n;
             chunkSize += step) {

            long long sumPar = 0;
            double startPar = omp_get_wtime();

            #pragma omp parallel num_threads(t)
            {
                long long localSum = 0;

                #pragma omp for schedule(dynamic, chunkSize)
                for (long long i = 0; i < n; i++) {
                    localSum += a[i];
                }

                #pragma omp atomic
                sumPar += localSum;
            }

            double timePar = omp_get_wtime() - startPar;
            writeCSV("speedup.csv", t, chunkSize,
                     timeSeq, timePar, timeSeq / timePar);
        }

        // ---------- Edge case: chunkSize > n ----------
        long long chunkSize = n * 2;

        long long sumPar = 0;
        double startPar = omp_get_wtime();

        #pragma omp parallel num_threads(t)
        {
            long long localSum = 0;

            #pragma omp for schedule(static, chunkSize)
            for (long long i = 0; i < n; i++) {
                localSum += a[i];
            }

            #pragma omp atomic
            sumPar += localSum;
        }

        double timePar = omp_get_wtime() - startPar;
        writeCSV("speedup.csv", t, chunkSize,
                 timeSeq, timePar, timeSeq / timePar);
    }

    return 0;
}
