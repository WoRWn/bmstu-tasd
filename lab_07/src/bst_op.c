#include "bst_op.h"
#include <stdlib.h>

static void free_bst_node(bst_node_t *node);
static exit_t insert_bst_node(bst_node_t *node, int value);
static bst_node_t *remove_bst_node(bst_t *tree, bst_node_t *target_node);

void init_bst(bst_t *tree)
{
    if (tree)
        tree->root = NULL;
}

void free_bst(bst_t *tree)
{
    if (tree)
    {
        free_bst_node(tree->root);
        tree->root = NULL;
    }
}

static void free_bst_node(bst_node_t *node)
{
    if (node)
    {
        free_bst_node(node->left);
        free_bst_node(node->right);
        free(node);
    }
}

exit_t create_bst_node(bst_node_t **new_node, int value)
{
    exit_t exit_code = OK;
    *new_node = malloc(sizeof(bst_node_t));
    if (!*new_node)
        exit_code = ALLOC_ERR;
    else
    {
        (*new_node)->value = value;
        (*new_node)->left = NULL;
        (*new_node)->right = NULL;
        (*new_node)->parent = NULL;
    }
    return exit_code;
}

exit_t search_bst_node(bst_t tree, int value, bst_node_t **node, int *cmp_cnt)
{
    exit_t exit_code = OK;
    if (tree.root == NULL)
        exit_code = EMPTY_TREE_ERR;
    else
    {
        int is_found = 0;
        bst_node_t *cur_node = tree.root;
        *cmp_cnt = 0;
        while (!is_found && cur_node != NULL)
        {
            (*cmp_cnt)++;
            if (value == cur_node->value)
            {
                is_found = 1;
                *node = cur_node;
            }
            else if (value < cur_node->value)
                cur_node = cur_node->left;
            else if (value > cur_node->value)
                cur_node = cur_node->right;
        }
        
        if (!is_found)
        {
            *node = NULL;
            exit_code = NODE_NOT_FOUND;
        }
    }
    return exit_code;
}

exit_t insert_bst(bst_t *tree, int value)
{
    exit_t exit_code = OK;
    if (tree->root == NULL)
    {
        exit_code = create_bst_node(&tree->root, value);
        if (exit_code == OK)
            tree->root->parent = NULL;
    }
    else
        exit_code = insert_bst_node(tree->root, value);
    return exit_code;
}

static exit_t insert_bst_node(bst_node_t *node, int value)
{
    exit_t exit_code = OK;
    if (value < node->value)
    {
        if (node->left == NULL)
        {
            exit_code = create_bst_node(&node->left, value);
            if (exit_code == OK)
                node->left->parent = node;
        }
        else
            exit_code = insert_bst_node(node->left, value);
    }
    else if (value > node->value)
    {
        if (node->right == NULL)
        {
            exit_code = create_bst_node(&node->right, value);
            if (exit_code == OK)
                node->right->parent = node;
        }
        else
            exit_code = insert_bst_node(node->right, value);
    }
    return exit_code;
}

exit_t remove_from_bst(bst_t *tree, int value)
{
    exit_t exit_code = OK;
    bst_node_t *target_node = NULL;
    int cmp_cnt = 0;
    exit_code = search_bst_node(*tree, value, &target_node, &cmp_cnt);
    if (exit_code == OK)
        remove_bst_node(tree, target_node);
    
    return exit_code;
}

static bst_node_t *remove_bst_node(bst_t *tree, bst_node_t *target_node)
{
    bst_node_t *result = NULL;
    bst_node_t *parent_node = target_node->parent;
    
    if (target_node->left == NULL && target_node->right == NULL)
    {
        if (!parent_node)
            tree->root = NULL;
        else
        {
            if (parent_node->left == target_node)
                parent_node->left = NULL;
            else
                parent_node->right = NULL;
        }
        free(target_node);
        result = NULL;
    }
    else if (target_node->left == NULL || target_node->right == NULL)
    {
        bst_node_t *child = (target_node->left != NULL) ? target_node->left : target_node->right;
        if (!parent_node)
            tree->root = child;
        else
        {
            if (parent_node->left == target_node)
                parent_node->left = child;
            else
                parent_node->right = child;
        }
        if (child != NULL)
            child->parent = parent_node;
            
        free(target_node);
        result = child;
    }
    else
    {
        bst_node_t *parent_max_left = target_node;
        bst_node_t *max_left = target_node->left;
        while (max_left->right != NULL)
        {
            parent_max_left = max_left;
            max_left = max_left->right;
        }

        if (parent_max_left == target_node)
            parent_max_left->left = max_left->left;
        else
            parent_max_left->right = max_left->left;

        max_left->left = target_node->left;
        max_left->right = target_node->right;

        if (!parent_node)
            tree->root = max_left;  
        else
        {
            if (parent_node->left == target_node)
                parent_node->left = max_left;
            else
                parent_node->right = max_left;
        }
        max_left->parent = parent_node;
        if (max_left->left != NULL)
            max_left->left->parent = max_left;
        if (max_left->right != NULL)
            max_left->right->parent = max_left;
            
        free(target_node);
        result = max_left;
    }
    return result;
}
