#include "mult.h"
#include "defines.h"
#include "sparse_vector.h"
#include "vector.h"
#include <stdio.h>
#include <stdlib.h>

int mult_vect_mtx(vect_t vector, mtx_t matrix, vect_t *result)
{
    result->size = matrix.cols;
    int exit_code = alloc_vector(result);
    if (exit_code == OK)
    {
        for (size_t j = 0; j < matrix.cols; j++)
        {
            result->vect[j] = 0;
            for (size_t i = 0; i < matrix.rows; i++)
                result->vect[j] += vector.vect[i] * matrix.mtx[i][j];
        }
    }
    return exit_code;
}

int mult_sparse_vect_mtx(sparse_vect_t vector, sparse_mtx_t matrix, sparse_vect_t *result)
{
    int exit_code = OK;
    result->size = matrix.cols;
    result->nz_size = 0;
    int *temp_result = calloc(matrix.cols, sizeof(int));
    if (!temp_result)
        exit_code = VECTOR_ALLOC_ERR;
    else
    {
        int *IP = calloc(vector.size, sizeof(int));
        if (!IP)
            exit_code = VECTOR_ALLOC_ERR;
        else
        {
            for (size_t i = 0; i < vector.nz_size; i++)
                IP[vector.ind[i]] = i + 1;

            for (size_t col = 0; col < matrix.cols; col++)
            {
                int sum = 0;
                int start = matrix.col_ptr[col];
                int end = matrix.col_ptr[col + 1];
                for (int k = start; k < end; k++)
                {
                    int row = matrix.row_ind[k];
                    int value = matrix.values[k];
                    if (IP[row] != 0)
                    {
                        int vec_position = IP[row] - 1;
                        int vec_value = vector.values[vec_position];
                        sum += vec_value * value;
                    }
                }
                temp_result[col] = sum;
            }
            for (size_t i = 0; i < matrix.cols; i++)
            {
                if (temp_result[i] != 0)
                    result->nz_size++;
            }
            exit_code = alloc_sparse_vector(result);
            if (exit_code == OK)
            {
                size_t idx = 0;
                for (size_t i = 0; i < matrix.cols; i++)
                {
                    if (temp_result[i] != 0)
                    {
                        result->values[idx] = temp_result[i];
                        result->ind[idx] = i;
                        idx++;
                    }
                }
            }
        }
        free(IP);
    }
    free(temp_result);
    return exit_code;
}
