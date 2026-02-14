#ifndef PRINT_TABLE_H
#define PRINT_TABLE_H
#include "defines.h"
#include <stdio.h>

void print_key_table(key_record_t *key_table, size_t records_cnt, char table_num);
void print_table(record_t *table, size_t records_cnt, char table_num);
void print_table_by_key(record_t *table, key_record_t *key_table, size_t records_cnt, char table_num);
void print_measure_table(double sort_table_time, double q_sort_table_time, double sort_key_table_time, double q_sort_key_table_time);

#endif
