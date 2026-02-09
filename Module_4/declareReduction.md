# Why do we need `declare reduction`
- Built in reduction works only for:
    * Simple types(int, double, long long)
    * Simple operations(+, * ....)

- But lets say we want to keep minimum Value and its index, it is not possible to do with build in reduction
- hence we define a struc
```c
struct MinPair {
    int val;
    long long idx;
};
```

- openMp cannot directly merge 2 local minPair so we use `declare reduction` to tell it how to reduce 2 MinPair Objects

- Its syntax is like
```c
#pragma omp declare reduction( \
    <operatorName> : <structName> : \
    omp_out = (omp_in.val < omp_out.val ? omp_in : omp_out) \
) initializer(omp_priv = {std::numeric_limits<int>::max(), -1})
```
# What is `omp_in` and `omp_out`
- They are special variables OpenMP provides only inside this pragma:
    * `omp_in` → the incoming value (one thread’s partial result)
    * `omp_out` → the accumulator / current merged result
    * Both of them are `MyStruct` Object

# Initializer
- This initialize the private copy of the thread (`omp_priv`) at the start of each thread by what is given, in this case -1.