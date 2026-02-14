#ifndef DEFINES_H
#define DEFINES_H
#include <stdio.h>

// enum exit_codes
// {
//     OK,
//     MENU_ERR,
//     MTX_ALLOC_ERR,
//     INVALID_MTX_ROWS,
//     INVALID_MTX_COLS,
//     FILL_METHOD_ERR,
//     INVALID_MTX_ELEM,
//     INVALID_MTX_ROW_IND,
//     INVALID_MTX_COL_IND,
//     INVALID_CHOICE,
//     INVALID_VECTOR_SIZE,
//     VECTOR_ALLOC_ERR,
//     INVALID_VECTOR_ELEM,
//     INVALID_VECTOR_IND,
//     NOT_EQUAL_SIZES_ERR
// };

enum lims
{
    ROWS = 10000,
    COLS = 10000,
    VECT_SIZE = 10000,
    MTX_ELEM = 10,
    VECT_ELEM = 10,
    STANDART_ROWS = 30,
    STANDART_COLS = 30,
    STANDART_SIZE = 30
};

typedef struct
{
    int **mtx;
    size_t rows;
    size_t cols;
} mtx_t;

typedef struct
{
    int *values;
    int *row_ind;
    int *col_ptr;

    size_t rows;
    size_t cols;
    size_t nz_size;
} sparse_mtx_t;

typedef struct
{
    int *vect;
    size_t size;
} vect_t;

typedef struct
{
    int *values;
    int *ind;

    size_t size;
    size_t nz_size;
} sparse_vect_t;

#endif
