#include <iostream>
#include <vector>
#include <random>
#include <omp.h>
#include <limits>

struct MinPair {
    int val;
    long long idx;
};

#pragma omp declare reduction( \
    minpair : MinPair : \
    omp_out = (omp_in.val < omp_out.val ? omp_in : omp_out) \
) initializer(omp_priv = {std::numeric_limits<int>::max(), -1})

int main() {
    long long N = 10000000;
    std::vector<int> a(N);

    std::mt19937 rng(12345);
    std::uniform_int_distribution<int> dist(-50, 50);

    for (long long i = 0; i < N; i++) a[i] = dist(rng);

    MinPair best{std::numeric_limits<int>::max(), -1};

    #pragma omp parallel for reduction(minpair:best)
    for (long long i = 0; i < N; i++) {
        MinPair candidate{a[i], i};
        if (candidate.val < best.val) best = candidate;
    }

    std::cout << "Min value = " << best.val
              << " at index = " << best.idx << "\n";
}
