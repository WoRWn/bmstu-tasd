#ifndef MULT_H
#define NULT_H
#include "defines.h"

int mult_vect_mtx(vect_t vector, mtx_t matrix, vect_t *result);
int mult_sparse_vect_mtx(sparse_vect_t vector, sparse_mtx_t matrix, sparse_vect_t *result);

#endif
