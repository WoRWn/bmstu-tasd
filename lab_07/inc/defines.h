#ifndef DEFINES_H
#define DEFINES_H

#include <stdio.h>

#define BUF_SIZE 256
#define MIN_TABLE_SIZE 11
#define LOAD_FACTOR 0.75

#define LIM_COLLISIONS 4

#define BST 0
#define AVLT 1

#define DIV 1
#define MUL 2

typedef enum exit_t
{
    OK,
    ALLOC_ERR,
    EMPTY_TREE_ERR,
    NODE_NOT_FOUND,
    MENU_ERR,
    INVALID_FILE_NAME,
    FILE_NOT_FOUND,
    INVALID_ELEM,
    DUPLICATE_ERR,
    EMPTY_TABLE_ERR,
    VALUE_NOT_FOUND
} exit_t;

typedef struct hash_stats_t
{
    int *collisions;
    int cmp_cnt;
    size_t (*func)(int, size_t);
    int lim_collisions;
} hash_stats_t;

#endif
