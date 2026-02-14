#ifndef SPARSE_VECTOR_H
#define SPARSE_VECTOR_H
#include "defines.h"

int input_sparse_vector(sparse_vect_t *vector);
int alloc_sparse_vector(sparse_vect_t *vector);
void free_sparse_vector(sparse_vect_t vector);
void print_sparse_vector(sparse_vect_t vector);

#endif