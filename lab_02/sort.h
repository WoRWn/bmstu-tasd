#ifndef SORT_H
#define SORT_H
#include "defines.h"
#include <stdio.h>

void sort_table(record_t *table, size_t records_cnt);
void quicker_sort_table(record_t *table, size_t records_cnt);
void sort_key_table(key_record_t *table, size_t records_cnt);
void quicker_sort_key_table(key_record_t *table, size_t records_cnt);

#endif
