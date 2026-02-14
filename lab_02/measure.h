#ifndef MEASURE_H
#define MEASURE_H
#include "defines.h"
#include <stdio.h>

void measure_sort_table(void (*sort_table)(record_t *, size_t), record_t *table, size_t records_cnt, double *avg_time);
void measure_key_table(void (*sort_table)(key_record_t *, size_t), key_record_t *table, size_t records_cnt, double *avg_time);

#endif
