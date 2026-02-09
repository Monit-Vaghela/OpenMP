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
- `Schedule` : This construct tells the compiler how to map the loop iterations to the threads, i.e what work each thread will get. [IMP: as these files are added later, the notes for them are in the code itself]

| Type     | What it does  | code |
|----------|---------------|------|
| Static   | It divides the work based on chunk sizes | `Module_3.5/static.c` (Later i add staticPlot.cpp to compare chunksize effect on speedup) |
| Dynamic | Now the iterations are pushed into a global queue, and each thread picks of from the global queue to some iteration | `Module 3.5/dynamic.cpp` |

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

![Image not Found](Assets/image11.png)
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
### 2) 
