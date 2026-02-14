#ifndef TREE_H
#define TREE_H
#include "defines.h"
#include <stdio.h>

typedef struct bst_node_t
{
    int value;
    struct bst_node_t *left;
    struct bst_node_t *right;
    struct bst_node_t *parent;
} bst_node_t;

typedef struct bst_t
{
    bst_node_t *root;
} bst_t;

void init_bst(bst_t *tree);
void free_bst(bst_t *tree);
exit_t create_bst_node(bst_node_t **new_node, int value);
exit_t search_bst_node(bst_t tree, int value, bst_node_t **node, int *cmp_cnt);
exit_t insert_bst(bst_t *tree, int value);
exit_t remove_from_bst(bst_t *tree, int value);

#endif
