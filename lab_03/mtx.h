#ifndef MTX_H
#define MTX_H
#include "defines.h"
#include <stdio.h>

int input_mtx_size(mtx_t *matrix);
int input_mtx(mtx_t *matrix);
int alloc_mtx(mtx_t *matrix);
void print_mtx(mtx_t matrix);
void free_mtx(mtx_t matrix);

#endif
