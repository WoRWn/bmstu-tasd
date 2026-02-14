#ifndef VECTOR_H
#define VECTOR_H
#include "defines.h"

int input_vector(vect_t *vector);
int alloc_vector(vect_t *vector);
void free_vector(vect_t vector);
void print_vector(vect_t vector);

#endif
