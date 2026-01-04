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

