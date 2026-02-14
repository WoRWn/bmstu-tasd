#ifndef CHANGE_MTX_H
#define CHANGE_MTX_H
#include "defines.h"

int regular_to_sparse_mtx(mtx_t temp_mtx, sparse_mtx_t *matrix);
int sparse_to_regular_mtx(sparse_mtx_t temp_mtx, mtx_t *matrix);

#endif