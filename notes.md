# The Course is at [Youtube](https://youtube.com/playlist?list=PLLX-Q6B8xqZ8n8bwjGdzBJ25X2utwnoEG&si=grA8Kb0V1W5C8epV)

# Course Outline
1. Getting Started With OpenMP
2. The Core features of OpenMP
3. Working with OpenMP
4. Advanced OpenMP Topics


# Moore's Law
- Forecasts that the number of transistors incorporated in a chip would approximately double every 24 months

## Performance Increase every year.
![Performance increase every year](Assets/image1.png)
- There are 2 methods for increasing performance
    1. Improving the Hardware quality
    2. Imporving the Software quality
- What does it mean to improve software quality?
    * It means to write the code in such a manner that it utillizes the most of the hardware

## THE POWER WALL
- The equation for power is : 
$$
\text{power} \propto \text{Voltage}^{2} * \text{frequency}
$$
- Hence even if we were to increase the performance by a little bit, there will be a greater need of power
- So we need to find to keep the performance level same but power level required lower, hence we opt for lower level hardware but optimize our code to most efficient manner. i.e our 2 method to increase performace


# Concurency V/s Parallelism
- Concurency means execution of mutilple task together but not simulataneously
- example how OS uses context switch to run multiple program on a single processor to make it feel like multiple programs are running at the same time
- Parallelism means as the name suggest running multiple task on different processors simultaneously

## Universe of programs
- We have multiple types of programs, we devide them into sets named
    * **Normal Programs** : P
    * **Concurrent Programs** : CP
    * **Parallel Programs** : PP
- $ PP \subseteq CP \subseteq P$

## How to Write a Parallel Program
1. Step 1 : Break the code into Concurrent Parts
2. Step 2 : Break the code into parallel parts which can be runned on multiple processors parallely
![image not found](Assets/image2.jpeg)

## Where does OpenMP Fits in all of this
-  It is an API for writing multithreaded aplications
- It gives a set of compiler directives and library routines for parallel Application programmers
- can be used with C and C++

## OpenMP Basic Defs : Solution Stack
![image not found](Assets/image3.png)
- We will mostly focus on User Layer


 ## OpenMP Core Syntax
 - The key idea behind OpenMP is that you don’t rewrite your program—instead, you annotate it with compiler directives that tell the compiler how to parallelize parts of the code.

 - Most of the constructs in OpenMP are compiler Directives of syntax
 ```c
 #pragma omp construct [clause[claues] ....]
 ```


    
### General Syntax breakdown
1. `#pragma`: 
    * `#pragma` is a standard way in C/C++ to give compiler-specific instructions
    * If the compiler does not support OpenMP, it simply ignores the directive
    * This makes OpenMP code portable and backward-compatible

2. omp
    * speficies that this pragma belongs to OpenMP

3. construct
    * Defines what kind of parallel behaviour is required

4. clause
    * optional modifiers whihc controls how the construct behaves

 - Example
 ```c
 #pragma omp parallel num_threads(4)
 ```
 - what this does
    * Creates a parallel region
    * The code immediately follows the directive
    * requests 4 threads
- proper code in `Module-1/1.c`
- to run compile using `gcc -fopenmp 1_hello_omp.c -o 1_hello_omp.exe`

 - The functions prototypes and types of files are present in `<omp.h>`

 - Most of the constructs are applied to a "Structured Blocks"
 - What are structured blocks?
    * Block of code where there is only a single entry point and a single exit point, it cannot leave from in between or jump in the middle of the block

- Important thing to understand is that OpenMP directives are
1. **Declarativ, not Imperative**
    * We describe what we want, not how to do it
2. **Scope-based**
    * directive is only applied to the next structured block not after it

# Shared Memory Computer
- normally A shared memory architecture looks like

![Image not found](Assets/image4.png)

- But in todays time shared memory looks more like

![Image not FOund](Assets/image5.png)
- on closer inspection we find that it is not a true shared space the only shared space is L3 cache between all the processors.

# How Threads work in OpenMP
- We have a master thread 
- whenever we required parallel programming we fork the master thread which multiple child thread each performing some operation is parallel
- The child threads along with the master thread is called a `team of threads`
- at the end of parallel execution we join all the child threads into master thread and the master thread continues the execution

![Image not Found](Assets/image6.png)
- Can be understood from code `Module_1/3_multiple_forks.c`
- compile `gcc fopenmp 3_multiple_forks.c -o 3_multiple_forks.exe`

# Understanding how threads see data
- If we allocate a variable outside of our parallel construct then all the threads can see and access the variable. i,e the variable is present on the HEAP

- Whereas if we define the variable inside the parallel construct strucred block then only the particualr thread can see the value. i.e value is present in thread stack

- run `Module_1/4_scope.c` for better understanding.


# Our Hello World program from Parallel Computing
- Our Running Example for this will be 
$$\int_0^1 \frac{4.0}{1 + x^2} \,dx = \pi$$

- We will calculate the area under the curve for this with serial and parallel methods and understand the difference

## Serial Code for this
- It is present in `Module_2/1.serial_int.c`
- for the code we first define the number of steps. i.e in how many rectangles we want to break our curve in.
- the we calculate the width of each rectangle

- then we need to calculate the mid point of the rectangle i.e done usine `x = (i + 0.5) * size of the rectangle()`
- then we calulate the function value at that point which gives the height of the rectangle, and we add it to our sum.

- hence to calculate the area of the curve we multiply each height value to its width i.e size of rectangle.


## Parallel Code for this
- Aprroaches

![Image not Found](Assets/image7.jpeg)

- we will try cyclic rotation
- code present in `Module_2/1.parallel_int.c`

- when comparing we can see that this parallel is taking more time than serial.
- This code is classic victim of False sharing

### False Sharing

![Image not Found](Assets/image8.png)

- we can use padding to get around false sharing. 
- code in `Module_2/2.comp.c`

# Syncronization
- With padding we are able to solve the issue of False sharing but now our code becomes architecture dependent which we want to avoid.
- to avoid that we remove the partial sum array completely and introduce the concept of syncronization.

## Two types of syncronization
1. **Barrier** : Each thread waits at barrier until all the other threads arrive
2. **Mutual Exclusion** : A block of code which only a single thread can access at an instant.

## High Level Syncronization
1. **Barrier**
```c
#pragma omp parallel
{
    int id = omp_get_thread_num();
    A[id] = big_cal1(id);
    #pragma omp barrier
    {
        B[id] = big_calc2(id, A);
    }
}
``` 
- Barrier is normally used for a block of code which requires completion of some previous calculation/step.
- run `Module_3/1_barrier.c`

2. **Critical**
- Critical exclusion is used to implement mutual exclusion
- Whenever you create a critical section, it creates a block of code which is only accessible to single thread at a time.
- This is mostly used for variables where race condition may occur.

```c
float res
#pragma omp parallel
{
    float sum;
    int tid,
    for(int i, i < V; i++){
        int B;
        //Do something

    }

    #pragma omp critical
    res += doSomethingElse(B);
}
```
- run `Module_3/2_critical.c`
- Do remember critical section takes a lot of time as it makes the other threads wait. so we need to make sure that critical section is not accessed every few miliseconds.

3. **Atomic**
- most of the race condition occurs due to statements which are executed in multiple cycles and they interleave between these cycle without commiting to the data.
- on the core level what atomic does is makes sure that these atomic statement are executed from start to end
- it is similar to critical section but for a single statement.

![Image not Found](Assets/image9.png)
```c
int X = 0;
#pragma omp parallel
{
    double tmp, B;
    B = DOIT();
    tmp = big_ugly(B);

    #pragma omp atomic
        X += tmp
}
```
## Exercise to change the code in `Module_2/1.parallel_int.c`
- change it so it does not have race condition and false sharing without using padding

- code in `Module_3/3.parallel_int.c`

# Work Sharing
- Work sharing is a concept in parallel programming where the total work of a program is divided among multiple threads or processes, so they can execute different parts of the same task concurrently.

## Work sharing construct
- It is the language-level directive or construct used in parallel programming that divides a block of work among threads.
- Common work sharing construct
    * **Loop Construct**
    * **Sections/section constructs**
    * **Single Construct**
    * **Task Construct**

### 1) Loop Construct
- Divides the loop iterations among threads.
- Really useful
```c
#pragma omp parallel
{
    #pragma omp for
        for(int i = 0; i < N; i++){
            do_something(i);
        }
}
```
- here we dont have to worry about what is the ID of the thread, how many threads there are, etc etc it is all done for us.
- run code `Module_3/4_for.c`, this code adds a and b parallely using for construct
- This cod may look like that it suffers from false sharing but, it does not as 
    * A cache line is 64 bytes i.e 16 integer value per cache line
    * by default OpenMp use `shedule(static)`
    * this give each thread 62500 contigous elements. `250000 / 4`
    ```c
    Thread 0 → c[0 ... 62499]
    Thread 1 → c[62500 ... 124999]
    Thread 2 → c[125000 ... 187499]
    Thread 3 → c[187500 ... 249999]
    ```
    * Hence only edge elements are shared. i.e not False sharing
    * but if we did something like
    ```c
    #pragma omp for schedule(static,1)
    ```
    * This will cause interleaving as now we are scheduling each thread 1 single contigous element at a time hence resulting in False sharing
- Conclusion
    * dont use parallel for very small arrays. specifically
    ```c
    ARR_SIZE <= cache_line_size / sizeof(int)
    ```

    * Be careful when using struct(common victim of false sharing)
    ```c
    struct {
    int x;
    int y;
    };
    ```
- Fun thing about for construct is that if we have multiple parallel section with for loops then openmp make sure each section gets the same number of iteration in same manner also across parallel block it works
- code in `Module_3/5_fun.c`
- do change the scheduling type to see if it makes any difference
- conclusion : if any `dynamic` then it wont be same

### 2) `Schedule` : This construct tells the compiler how to map the loop iterations to the threads, i.e what work each thread will get. [IMP: as these files are added later, the notes for them are in the code itself also the codes from now will be in cpp]

| Type     | What it does  | code |
|----------|---------------|------|
| Static   | It divides the work based on chunk sizes | `Module_3.5/static.c` (Later i add staticPlot.cpp to compare chunksize effect on speedup) |
| Dynamic | Now the iterations are pushed into a global queue, and each thread picks of from the global queue to some iteration | `Module 3.5/dynamic.cpp` |
| Guided | Best of both worlds, it start of with big chunk but overtime decrease the chunk size to either 1 or the given chunksize | `No code` |
| Runtime | Mostly used for testing, you can define some runtime env so we can select the type of scheduling at runtime | `No code` |
| Auto | compiler decides what is best | `No code` |

#### a) Static
- From the image below we can see that even though chunkSize is small we will get ok ok speedup
- But as chunksize starts getting in the later 75% size speedUp decreases
- Speed up is good and consistent in the middle part.
- if you can see, this data is affected by the number of threads as well.
- So it is important to find the perfect balance between number of threads and total iteration

![Image not Found](Assets/image10.png)

#### b) dynamic
- Dynamic is difficult to manage with SIMD type of code as it incurs a lot of overhead
- below is the plot of it
- If you comapre dynamic and static performance, It will be observed that dynamic is better
- But IT IS DIFFICULT TO CONTROL.
- code in `Module 3.5/stvsdy.cpp` explains where static is better and where dynamic is better. !!!WARINING THE CODE HAS 3 ARRAYS OF size 10^9 WHIHC YOUR PC MAY NOT TO BE ABLE TO HANDLE
![Image not Found](Assets/image11.png)

### 3) Reduction
- basically does what ever we did with aggregation of localSum automatically
- it creates a local copy of the global variable for each thread and then add them in critical/atomic section at the end
- it just does it highly efficiently
- you can create your own function of reduction to tell openMp how to perform this reduction
- codes are in `Module_4`

# Implied barriers v/s explicit ones
- in openMp there are some constructs which has implied barries, i.e end of their section every thread must wait to finish
    * `#pragma omp parallel` **IMP NOTE: this can never be turned off**
    * `#pragma omp for` - can be turned off using `nowait`
    * `#pragma omp sections`
- we need to be very care ful knowing which construct has an implied barrier and which does not.

- `master` does need barrier, basically master block says that only the master thread will run this code
- `single` does not, basically says any thread can run this code, but only one will.

# Locks in OpenMP
- Locks are synchronization mechanisms that provide more fine-grained control than critical sections
- They allow you to protect shared resources by ensuring only one thread can access them at a time
- Unlike critical sections (which are anonymous), locks are named objects that you can pass around and manage explicitly

## Why use Locks?
- More flexible than `#pragma omp critical`
- You can have multiple different locks protecting different resources
- Useful when you need to lock/unlock in different parts of code
- Can check if a lock is available without blocking (using `test_lock`)

## Basic Algorithm for using Locks
```
1. Declare a lock variable
2. Initialize the lock before parallel region
3. In parallel region:
   - Acquire the lock (set_lock)
   - Access/modify shared resource
   - Release the lock (unset_lock)
4. After parallel region, destroy the lock
```

## Lock Functions in OpenMP

### 1) `omp_init_lock()`
- **Purpose**: Initialize a lock before use
- **When to use**: Must be called before the lock can be used, typically before the parallel region
- **Syntax**:
```c
omp_lock_t my_lock;
omp_init_lock(&my_lock);
```

### 2) `omp_set_lock()`
- **Purpose**: Acquire/lock the lock (blocks if lock is already held by another thread)
- **When to use**: Before accessing the shared resource you want to protect
- **Syntax**:
```c
omp_set_lock(&my_lock);
// Critical section - only one thread at a time
omp_unset_lock(&my_lock);
```
- **Behavior**: If lock is available → thread acquires it and continues. If lock is held by another thread → calling thread waits (blocks) until lock is released

### 3) `omp_unset_lock()`
- **Purpose**: Release/unlock the lock
- **When to use**: After you're done accessing the shared resource
- **Syntax**:
```c
omp_set_lock(&my_lock);
// Do work with shared data
omp_unset_lock(&my_lock);
```
- **Important**: Only the thread that acquired the lock can release it

### 4) `omp_destroy_lock()`
- **Purpose**: Clean up and destroy the lock
- **When to use**: After all parallel work is done and lock is no longer needed
- **Syntax**:
```c
omp_destroy_lock(&my_lock);
```
- **Important**: Must be called after lock is no longer in use to free resources

### 5) `omp_test_lock()`
- **Purpose**: Try to acquire the lock without blocking
- **When to use**: When you want to check if lock is available and do something else if it's not
- **Syntax**:
```c
if(omp_test_lock(&my_lock)) {
    // Lock was available and is now acquired
    // Do work
    omp_unset_lock(&my_lock);
} else {
    // Lock was not available
    // Do alternative work
}
```
- **Returns**: Non-zero (true) if lock was acquired, 0 (false) if lock was already held
- **Behavior**: Non-blocking - returns immediately whether or not lock was acquired

## Example Usage
```c
#include <omp.h>
#include <stdio.h>

omp_lock_t writelock;

int main() {
    int counter = 0;
    
    // Step 1: Initialize lock
    omp_init_lock(&writelock);
    
    // Step 2: Use lock in parallel region
    #pragma omp parallel num_threads(4)
    {
        for(int i = 0; i < 1000; i++) {
            // Step 3: Acquire lock
            omp_set_lock(&writelock);
            counter++;
            // Step 4: Release lock
            omp_unset_lock(&writelock);
        }
    }
    
    // Step 5: Destroy lock
    omp_destroy_lock(&writelock);
    
    printf("Counter = %d\n", counter);
    return 0;
}
```

## Lock vs Critical Section
- **Critical Section**: Anonymous, compiler manages it
```c
#pragma omp critical
{
    counter++;
}
```

- **Locks**: Named, you manage it explicitly
```c
omp_set_lock(&my_lock);
counter++;
omp_unset_lock(&my_lock);
```

## When to use Locks over Critical?
1. When you need multiple different protected regions (multiple locks for different data)
2. When you need to pass the lock to functions
3. When you want to try acquiring without blocking (`test_lock`)
4. When you need more control over lock lifetime

- code in `Module_5/lock.cpp`
