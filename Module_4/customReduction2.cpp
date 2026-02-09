#include <iostream>
#include <vector>
#include <random>
#include <omp.h>
#include <limits>

struct MinMaxPair {
    int maxVal;
    long long maxIdx;
    int minVal;
    long long minIdx;
};

static inline MinMaxPair combineMinMax(MinMaxPair out, MinMaxPair in) {
    if (in.maxVal > out.maxVal) {
        out.maxVal = in.maxVal;
        out.maxIdx = in.maxIdx;
    }
    if (in.minVal < out.minVal) {
        out.minVal = in.minVal;
        out.minIdx = in.minIdx;
    }
    return out;
}

#pragma omp declare reduction( \
    minmaxpair : MinMaxPair : \
    omp_out = combineMinMax(omp_out, omp_in) \
) initializer(omp_priv = { \
    std::numeric_limits<int>::min(), -1, \
    std::numeric_limits<int>::max(), -1 \
})

int main() {
    long long N = 10000000;
    std::vector<int> a(N);

    std::mt19937 rng(12345);
    std::uniform_int_distribution<int> dist(-50, 50);
    for (long long i = 0; i < N; i++) a[i] = dist(rng);

    MinMaxPair ans{
        std::numeric_limits<int>::min(), -1,
        std::numeric_limits<int>::max(), -1
    };

    #pragma omp parallel for reduction(minmaxpair:ans)
    for (long long i = 0; i < N; i++) {
        MinMaxPair cand{a[i], i, a[i], i};
        ans = combineMinMax(ans, cand); 
    }

    std::cout << "MAX = " << ans.maxVal << " at " << ans.maxIdx << "\n";
    std::cout << "MIN = " << ans.minVal << " at " << ans.minIdx << "\n";
}
