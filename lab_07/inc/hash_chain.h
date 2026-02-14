#ifndef HASH_CHAIN_H
#define HASH_CHAIN_H

#include <stdio.h>
#include "defines.h"

typedef struct node_t
{
    int value;
    struct node_t *next;
} node_t;

typedef struct hash_chain_slot_t
{
    node_t *head;
} hash_chain_slot_t;

typedef struct hash_chain_t
{
    hash_chain_slot_t *slots;
    size_t size;
    size_t capacity;
} hash_chain_t;

exit_t init_hash_chain(hash_chain_t *table, hash_stats_t *stats);
void free_hash_chain(hash_chain_t *table);
exit_t insert_hash_chain(hash_chain_t *table, int value, size_t (*hash_func)(int, size_t), hash_stats_t *stats, int allow_restruct);
exit_t delete_from_hash_chain(hash_chain_t *table, int value, size_t (*hash_func)(int, size_t), hash_stats_t *stats);
exit_t search_hash_chain(hash_chain_t *table, int value, size_t (*hash_func)(int, size_t), size_t *found_pos, hash_stats_t *stats);
void print_hash_chain(hash_chain_t table, hash_stats_t *stats);
void clear_hash_chain(hash_chain_t *table);
exit_t restruct_table_chain(hash_chain_t *table, hash_stats_t *stats, size_t (*hash_func)(int, size_t), size_t new_capacity);

#endif
