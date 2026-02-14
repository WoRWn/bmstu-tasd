#ifndef TREE_H
#define TREE_H
#include "defines.h"
#include <stdio.h>

#define PRINT 0
#define NO_PRINT 1

typedef struct node_t
{
    int value;
    struct node_t *left;
    struct node_t *right;
} node_t;

typedef struct tree_t
{
    node_t *root;
} tree_t;

void init_tree(tree_t *tree);
void free_tree(tree_t *tree);
exit_t create_node(node_t **new_node, int value);
void tree_traversal_prefix(tree_t tree);
void tree_traversal_infix(tree_t tree, int mode);
void tree_traversal_postfix(tree_t tree);
exit_t search_tree_node(tree_t tree, int value, node_t **node, node_t **parent_node, int *pos);
exit_t insert_tree(tree_t *tree, int value);
exit_t remove_tree(tree_t *tree, int value);
void print_tree(tree_t *tree);
exit_t count_tree_level_nodes(tree_t *tree, int **nodes_cnt, size_t *len);
exit_t count_tree_height(tree_t *tree, int *height);

#endif