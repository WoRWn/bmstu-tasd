#ifndef FILEOP_H
#define FILEOP_H
#include <stdio.h>
#include "defines.h"
#include "hash_open.h"
#include "hash_chain.h"

exit_t parse_tree_from_file(void *tree, int tree_type, char *filename);
exit_t input_filename(char *filename);
exit_t add_num_in_file(char *filename, char *args, int value);
exit_t del_num_from_file(char *filename, char *args, int value);
exit_t parse_hash_open_from_file(hash_open_t *table, char *filename, size_t (*hash_func)(int, size_t), hash_stats_t *stats);
exit_t parse_hash_chain_from_file(hash_chain_t *table, char *filename, size_t (*hash_func)(int, size_t), hash_stats_t *stats);

#endif
