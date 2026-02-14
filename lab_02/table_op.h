#ifndef TABLE_OP_H
#define TABLE_OP_H
#include "defines.h"
#include <stdio.h>

int parse_table(record_t *table, size_t *records_cnt, char *filename);
int add_record(record_t *table, size_t *records_cnt);
int update_table(record_t *table, size_t records_cnt, char *filename);
void create_key_table(key_record_t *key_table, size_t records_cnt, record_t *table);
int find_novels_by_author(record_t *table, size_t records_cnt, char novels[][NAME_LEN + 1], size_t *novels_cnt);
int delete_record(record_t *table, size_t *records_cnt);

#endif
