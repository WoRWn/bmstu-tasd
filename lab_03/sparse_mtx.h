#ifndef CSC_MTX_H
#define CSC_MTX_H
#include "defines.h"

int input_sparse_mtx_size(sparse_mtx_t *matrix);
int input_sparse_mtx(sparse_mtx_t *matrix);
int alloc_sparse_mtx(sparse_mtx_t *matrix);
void print_sparse_mtx(sparse_mtx_t matrix);
void free_sparse_mtx(sparse_mtx_t matrix);

#endif
