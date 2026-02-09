#include <iostream>
#include <vector>
#include <omp.h>
using namespace std;

void staticOnly(int n){
    /*
    normally Static should take the work and divide it equally about threads
    lets test it.
    on testing we will find the the work is distributed equally with
    each thread getting 25000000 iterations.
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

        #pragma omp for schedule(static)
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

void staticWithChunks(int n){
    /*
    Static Scheduling provides user to select the chunksize user wants
    this time we will write the program in such a manner
    that we try different chunk size and see how different threads get works
    
    As noticed, specifying the chunk size has to be done carefully
    if we were to make any mistake in specifying the chunk size, 
    some threads may end up doing more work than required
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
    for(int chunkSize = 123456; chunkSize < n * 10; chunkSize *= step){
        cout << "ChunkSize " << chunkSize << "\t{\n";
        long long sumPar = 0;
        double startPar = omp_get_wtime();
        #pragma omp parallel num_threads(4)
        {
            int tid = omp_get_thread_num();
            int iterationDone = 0;
            long long localSum = 0;

            #pragma omp for schedule(static, chunkSize)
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

void staticWithChunksOnExtremes(int n){
    /*
    I wanted to do one more testing to see what happens if the chunksize
    lies on both extremas. i.e either they are too small or too big.

    my main focus will be spedeup and how it is affected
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

    // Code for closer to 0
    int step = 10;
    for(int chunkSize = 10 ; chunkSize < n / 4; chunkSize *= step){
        cout << "ChunkSize " << chunkSize << "\t{\n";
        long long sumPar = 0;
        double startPar = omp_get_wtime();
        #pragma omp parallel num_threads(4)
        {
            int tid = omp_get_thread_num();
            int iterationDone = 0;
            long long localSum = 0;

            #pragma omp for schedule(static, chunkSize)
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

    // Closer to n
    step = 2;
    for(int chunkSize = n / 100; chunkSize < n * 10; chunkSize *= step){
        cout << "ChunkSize " << chunkSize << "\t{\n";
        long long sumPar = 0;
        double startPar = omp_get_wtime();
        #pragma omp parallel num_threads(4)
        {
            int tid = omp_get_thread_num();
            int iterationDone = 0;
            long long localSum = 0;

            #pragma omp for schedule(static, chunkSize)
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
    staticOnly(100000000);

    // Static
    // staticWithChunks(100000000);

    // staticWithChunksOnExtremes(10000000);
}
