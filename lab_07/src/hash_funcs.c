#include "defines.h"
#include "hash_funcs.h"
#include <stdlib.h>
#include <math.h>

#define KNUTH_CONST 0.61803398

size_t hash_func_del(int key, size_t capacity)
{
    return (size_t) (abs(key) % capacity);
}

size_t hash_func_mul(int key, size_t capacity)
{
    double temp = (double)abs(key) * KNUTH_CONST;
    double fractional = temp - floor(temp);
    return (size_t)(int)(capacity * fractional);
}
