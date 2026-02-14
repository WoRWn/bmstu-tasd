#ifndef AVL_TREE_OP_H
#define AVL_TREE_OP_H

#include "defines.h"

typedef struct avlt_node_t
{
    int value;
    struct avlt_node_t *left;
    struct avlt_node_t *right;
    struct avlt_node_t *parent;
    int bfactor;
} avlt_node_t;

typedef struct avlt_t
{
    avlt_node_t *root;
} avlt_t;

void init_avlt(avlt_t *tree);
void free_avlt(avlt_t *tree);
exit_t create_avlt_node(avlt_node_t **new_node, int value);
exit_t search_avlt_node(avlt_t tree, int value, avlt_node_t **node, int *cmp_cnt);
exit_t insert_avlt(avlt_t *tree, int value);
exit_t remove_from_avlt(avlt_t *tree, int value);

#endif
