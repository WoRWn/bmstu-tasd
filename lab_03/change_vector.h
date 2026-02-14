#ifndef CHANGE_VECTOR_H
#define CHANGE_VECTOR_H
#include "defines.h"

int regular_to_sparse_vector(vect_t temp_vector, sparse_vect_t *vector);
int sparse_to_regular_vector(sparse_vect_t temp_vector, vect_t *vector);

#endif
