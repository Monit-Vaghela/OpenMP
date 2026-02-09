#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <omp.h>
#include <chrono>


using namespace std;
using namespace chrono;

int main(int argc, char** argv) {
    long long N = 10000000;
    if (argc >= 2) N = std::stoll(argv[1]);

    std::vector<int> a(N), b(N);

    std::mt19937 rng(12345);
    std::uniform_int_distribution<int> dist(0, 9);

    for (long long i = 0; i < N; i++) {
        a[i] = dist(rng);
        b[i] = dist(rng);
    }

    int preview = (int)std::min<long long>(N, 10);
    
    
    // -----------------------------
    // TODO 1: SUM of array A
    // Goal: sumA = sum(a[i])
    // Use: #pragma omp parallel for reduction(+:sumA)
    // -----------------------------

    // Sequential
    long long seqSum = 0;
    auto start = high_resolution_clock::now();
    for(int i = 0; i < N; i++){
        seqSum += a[i];
    }
    auto end = high_resolution_clock::now();
    auto seqTime = duration_cast<microseconds>(end - start);

    // Parallel
    long long parSum = 0;
    start = high_resolution_clock::now();
    #pragma omp parallel for reduction(+:parSum)
        for(int i = 0; i < N; i++){
            parSum += a[i];
        }
    end = high_resolution_clock::now();
    auto parTime = duration_cast<microseconds>(end - start);
    cout << "sumA : Seq " << seqSum<< ", Par " << parSum << "\n";
    cout << "Speedup: " << (double)seqTime.count() / (double)parTime.count() << "\n";

    // -----------------------------
    // TODO 2: MAX of array A
    // Goal: mx = max(a[i])
    // Use: #pragma omp parallel for reduction(max:mx)
    // -----------------------------
    
    // Sequential
    int seqmx = -1;
    start = high_resolution_clock::now();
    for(int i = 0; i < N; i++){
        if(a[i] > seqmx) seqmx = a[i];
    }
    end = high_resolution_clock::now();
    seqTime = duration_cast<microseconds>(end - start);

    // TODO: write your parallel reduction loop here
    long long parmx = -1;
    start = high_resolution_clock::now();
    #pragma omp parallel for reduction(max:parmx)
        for(int i = 0; i < N; i++){
            if(a[i] > parmx) parmx = a[i];
        }
    end = high_resolution_clock::now();
    parTime = duration_cast<microseconds>(end - start);
    cout << "maxA : Seq " << seqmx<< ", Par " << parmx << "\n";
    cout << "Speedup: " << (double)seqTime.count() / (double)parTime.count() << "\n";
    

    // -----------------------------
    // TODO 3: DOT PRODUCT (A·B)
    // Goal: dot = sum(a[i] * b[i])
    // Use: #pragma omp parallel for reduction(+:dot)
    // Tip: use long long to avoid overflow
    // -----------------------------

    // Seq
    long long seqDot = 0;
    start = high_resolution_clock::now();
    for(int i = 0; i < N; i++){
        seqDot += a[i] * b[i];
    }
    end = high_resolution_clock::now();
    seqTime = duration_cast<microseconds>(end - start);

    long long parDot = 0;
    // TODO: write your parallel reduction loop here
    start = high_resolution_clock::now();
    #pragma omp parallel for reduction(+:parDot)
    for(int i = 0; i < N; i++){
        parDot += a[i] * b[i];
    }
    end = high_resolution_clock::now();
    parTime = duration_cast<microseconds>(end - start);

    std::cout << "dot(A,B) Seq " << seqDot<< ", Par " << parDot << "\n";
    cout << "Speedup: " << (double)seqTime.count() / (double)parTime.count() << "\n";
    return 0;
}
