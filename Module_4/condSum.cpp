#include <iostream>
#include <vector>
#include <omp.h>

int main() {
    std::vector<int> a = {1,2,3,4,5,6,7,8,9,10};

    int countEven = 0;

    #pragma omp parallel for reduction(+:countEven)
    for (int i = 0; i < (int)a.size(); i++) {
        if (a[i] % 2 == 0) countEven += 1;
    }

    std::cout << "Even count = " << countEven << "\n";
}
