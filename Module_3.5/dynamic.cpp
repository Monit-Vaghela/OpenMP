#include <iostream>
#include <vector>
#include <omp.h>
using namespace std;

void dynamicOnly(int n){
    /*
    Here similar to static code we will first try using only the dynamic
    
    in the speed up we see that the code gives speedDown but the same code
    with static gives speed up, so why speed down here

    in dynamic the thread asks to the schedule "More work for me to do"

    the scheduler checks and then gives a chunk to this thread, by default chunkSize = 1
    i.e after every iteration with are incurring overhead.
    */
    cout << "{\n";
    std::vector<int> a(n, 1);

    // Sequential Code
    double startSeq = omp_get_wtime();

    long long sumSeq = 0;
    for (int i = 0; i < n; i++) {
        sumSeq += a[i];
    }

    double endSeq = omp_get_wtime();
    double timeSeq = endSeq - startSeq;

    long long sumPar = 0;
    double startPar = omp_get_wtime();
    #pragma omp parallel num_threads(4)
    {
        int tid = omp_get_thread_num();
        int iterationDone = 0;
        long long localSum = 0;

        #pragma omp for schedule(dynamic)
        for(int i = 0; i < n; i++){
            iterationDone++;
            localSum += a[i];
        }

        #pragma omp critical
        {
            cout << "\tThread " << tid << " worked on iterations " 
             << iterationDone << endl;
        }
        

        #pragma omp atomic
        sumPar += localSum;
    }
    double endPar = omp_get_wtime();
    double timePar = endPar - startPar;

    std::cout << "\tSumSeq = " << sumSeq << "\n";
    std::cout << "\tSumPar = " << sumPar << "\n";
    double speedup = timeSeq / timePar;
    cout << "\tSpeedup = " << speedup << "x" << endl;
    cout << "}\n";
}

void dynamicWithChunk(int n){
    /*
    Now we can see speedup, stil compared to static this does not 
    compare well with the same chunkSize, this is because dynamic always 
    has some overhead over static.

    so where to use dynamic overstatic.
    whenever we the work in different chunk takes different time,
    here the work done is static(not much differnce in any work),
    if work to be done differs with iterations we will use dynamic
    */
    cout << "{\n";
        std::vector<int> a(n, 1);

        // Sequential Code
        double startSeq = omp_get_wtime();

        long long sumSeq = 0;
        for (int i = 0; i < n; i++) {
            sumSeq += a[i];
        }

        double endSeq = omp_get_wtime();
        double timeSeq = endSeq - startSeq;

        int step = 10;
        for(int chunkSize = 1000; chunkSize < n * 10; chunkSize *= step){
            cout << "ChunkSize " << chunkSize << "\t{\n";
            long long sumPar = 0;
            double startPar = omp_get_wtime();
            #pragma omp parallel num_threads(4)
            {
                int tid = omp_get_thread_num();
                int iterationDone = 0;
                long long localSum = 0;

                #pragma omp for schedule(dynamic, chunkSize)
                for(int i = 0; i < n; i++){
                    iterationDone++;
                    localSum += a[i];
                }

                #pragma omp critical
                {
                    cout << "\t\tThread " << tid << " worked on iterations " 
                    << iterationDone << endl;
                }
                

                #pragma omp atomic
                sumPar += localSum;
            }
            double endPar = omp_get_wtime();
            double timePar = endPar - startPar;

            std::cout << "\t\tSumSeq = " << sumSeq << "\n";
            std::cout << "\t\tSumPar = " << sumPar << "\n";
            double speedup = timeSeq / timePar;
            cout << "\t\tSpeedup = " << speedup << "x" << endl;
            cout << "\t}\n";
        }
        cout << "}\n";
}

int main() {
    // Static Only
    dynamicOnly(100000000);

    dynamicWithChunk(10000000);
}
