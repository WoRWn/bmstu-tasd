#ifndef HASH_OPEN_H
#define HASH_OPEN_H

#include <stdio.h>

#define EMPTY 0
#define OCCUPIED 1
#define DELETED 2

typedef struct hash_open_slot_t
{
    int value;
    int status;
} hash_open_slot_t;

typedef struct hash_open_t
{
    hash_open_slot_t *slots;
    size_t size;
    size_t capacity;
} hash_open_t;

exit_t init_hash_open(hash_open_t *table, hash_stats_t *stats);
void free_hash_open(hash_open_t *table);
exit_t insert_hash_open(hash_open_t *table, int value, size_t (*hash_func)(int, size_t), hash_stats_t *stats, int allow_restruct);
exit_t delete_from_hash_open(hash_open_t *table, int value, size_t (*hash_func)(int, size_t), hash_stats_t *stats);
exit_t search_hash_open(hash_open_t *table, int value, size_t (*hash_func)(int, size_t), size_t *found_pos, hash_stats_t *stats);
void print_hash_open(hash_open_t table, hash_stats_t *stats);
void clear_hash_open(hash_open_t *table);
exit_t restruct_table(hash_open_t *table, hash_stats_t *stats, size_t (*hash_func)(int, size_t), size_t new_capacity);

#endif
