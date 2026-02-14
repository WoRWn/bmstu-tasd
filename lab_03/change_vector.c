#include "change_vector.h"
#include "defines.h"
#include "sparse_vector.h"
#include "vector.h"
#include <stdio.h>

int regular_to_sparse_vector(vect_t temp_vector, sparse_vect_t *vector)
{
    vector->size = temp_vector.size;
    vector->nz_size = 0;
    for (size_t i = 0; i < temp_vector.size; i++)
        if (temp_vector.vect[i] != 0)
            vector->nz_size++;

    int exit_code = alloc_sparse_vector(vector);
    if (exit_code == OK)
    {
        size_t j = 0;
        for (size_t i = 0; i < temp_vector.size; i++)
            if (temp_vector.vect[i] != 0)
            {
                vector->values[j] = temp_vector.vect[i];
                vector->ind[j++] = i;
            }
    }
    return exit_code;
}

int sparse_to_regular_vector(sparse_vect_t temp_vector, vect_t *vector)
{
    vector->size = temp_vector.size;
    int exit_code = alloc_vector(vector);
    if (exit_code == OK)
    {
        for (size_t i = 0; i < temp_vector.nz_size; i++)
            vector->vect[temp_vector.ind[i]] = temp_vector.values[i];
    }
    return exit_code;
}