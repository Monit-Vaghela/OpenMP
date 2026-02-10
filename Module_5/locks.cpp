#include <omp.h>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

#define N 1000000
#define UNIQUE 1000  // Changed from 10 to 1000
#define NUM_THREADS 4


int main(){
    /*
    In this code we will create a random array with elements ranging from 1 to 1000
    and we will count these elements and later print it to see if we were correct or not
    */
    // Initialize locks
    vector<omp_lock_t> locks(UNIQUE);
    for(int i = 0; i < UNIQUE; i++){
        omp_init_lock(&locks[i]);
    }
    
    // Create array with random integers from 1 to 1000
    vector<int> a(N);
    srand(time(NULL));  // Seed the random number generator
    
    for(int i = 0; i < N; i++){
        a[i] = (rand() % 1000) + 1;  // Random number from 1 to 1000
    }

    // first lets do a sequential count
    vector<int> seqCount(UNIQUE, 0);
    for(int i = 0; i < N; i++){
        seqCount[a[i] - 1]++;
    }
    
    // now lets do it parallely with locks.
    vector<int> parCount(UNIQUE, 0);
    #pragma omp parallel for num_threads(NUM_THREADS)
        for(int i = 0; i < N; i++){
            omp_set_lock(&locks[a[i] - 1]);
            parCount[a[i] - 1]++;
            omp_unset_lock(&locks[a[i] - 1]);
        }
        
    
    
    // Destroy locks after use
    for(int i = 0; i < UNIQUE; i++){
        omp_destroy_lock(&locks[i]);
    }

    // compare both.
    for(int i = 0; i < UNIQUE; i++){
        if(seqCount[i] != parCount[i]){
            cout << i + 1 << " NOT EQUAL\n";
            return 0;
        }
    }

    cout << "ALL EQUAL\n";
    return 0;
}