#include <omp.h>
#include <stdio.h>

void someFunction(int *arr, int *new_arr, int ID){
    printf("someFunction(%u, %u, %d)\n", arr, new_arr, ID);
}

int main(){
    int arr[1000];
    for(int i = 0; i < 1000; i++){
        arr[i] = i;
    }
    #pragma omp parallel num_threads(4)
    {
        int new_arr[1000];
        int ID = omp_get_thread_num();
        someFunction(arr, new_arr, ID);
    }
}