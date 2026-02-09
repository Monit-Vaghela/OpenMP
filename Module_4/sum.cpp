#include <iostream>
#include <vector>
#include <omp.h>

int main() {
    int n = 100000000;
    std::vector<int> a(n, 1);

    long long sum = 0;

    #pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < n; i++) {
        sum += a[i];
    }

    std::cout << "Sum = " << sum << "\n";
}
