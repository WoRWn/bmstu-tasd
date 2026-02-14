#include "defines.h"
#include "mtx.h"
#include "sparse_mtx.h"
#include <stdio.h>
#include <stdlib.h>

int regular_to_sparse_mtx(mtx_t temp_mtx, sparse_mtx_t *matrix)
{
    matrix->rows = temp_mtx.rows;
    matrix->cols = temp_mtx.cols;
    matrix->nz_size = 0;
    for (size_t i = 0; i < temp_mtx.rows; i++)
        for (size_t j = 0; j < temp_mtx.cols; j++)
            if (temp_mtx.mtx[i][j] != 0)
                matrix->nz_size++;
    int exit_code = alloc_sparse_mtx(matrix);
    if (exit_code == OK)
    {
        size_t k = 0;
        for (size_t j = 0; j < temp_mtx.cols; j++)
        {
            int first_col_ind = -1;
            for (size_t i = 0; i < temp_mtx.rows; i++)
            {
                if (temp_mtx.mtx[i][j] != 0)
                {
                    matrix->values[k] = temp_mtx.mtx[i][j];
                    matrix->row_ind[k] = i;
                    if (first_col_ind == -1)
                    {
                        matrix->col_ptr[j] = k;
                        first_col_ind = k;
                    }
                    k++;
                }
            }
            if (first_col_ind == -1)
                matrix->col_ptr[j] = k;
        }
        matrix->col_ptr[matrix->cols] = matrix->nz_size;
    }
    return exit_code;
}

int sparse_to_regular_mtx(sparse_mtx_t temp_mtx, mtx_t *matrix)
{
    matrix->rows = temp_mtx.rows;
    matrix->cols = temp_mtx.cols;
    int exit_code = alloc_mtx(matrix);
    if (exit_code == OK)
    {
        for (size_t j = 0; j < temp_mtx.cols; j++)
        {
            int start = temp_mtx.col_ptr[j];
            int end = temp_mtx.col_ptr[j + 1];
            for (int k = start; k < end; k++)
            {
                int row = temp_mtx.row_ind[k];
                int value = temp_mtx.values[k];
                matrix->mtx[row][j] = value;
            }
        }
    }
    return exit_code;
}
