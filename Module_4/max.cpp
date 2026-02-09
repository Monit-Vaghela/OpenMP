#include <iostream>
#include <vector>
#include <omp.h>
#include <limits>

int main() {
    std::vector<int> a = {5, 12, 7, 99, 31, 2, 88};

    int mx = std::numeric_limits<int>::min();

    #pragma omp parallel for reduction(max:mx)
    for (int i = 0; i < (int)a.size(); i++) {
        if (a[i] > mx) mx = a[i];
    }

    std::cout << "Max = " << mx << "\n";
}
