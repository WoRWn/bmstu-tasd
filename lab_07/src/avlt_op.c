#include "avlt_op.h"
#include <stdlib.h>
#include <stdio.h>
#include "tree_io.h"

static void free_avlt_node(avlt_node_t *node);
static exit_t insert_avlt_node(avlt_node_t *node, int value);
static avlt_node_t *remove_avlt_node(avlt_t *tree, avlt_node_t *target_node);
static avlt_node_t *balance_node(avlt_node_t *node);
static avlt_node_t *rotate_right(avlt_node_t *node);
static avlt_node_t *rotate_left(avlt_node_t *node);
static void update_bfactor(avlt_node_t *node);
static int get_height(avlt_node_t *node);

void init_avlt(avlt_t *tree)
{
    if (tree)
        tree->root = NULL;
}

void free_avlt(avlt_t *tree)
{
    if (tree)
    {
        free_avlt_node(tree->root);
        tree->root = NULL;
    }
}

static void free_avlt_node(avlt_node_t *node)
{
    if (node)
    {
        free_avlt_node(node->left);
        free_avlt_node(node->right);
        free(node);
    }
}

exit_t create_avlt_node(avlt_node_t **new_node, int value)
{
    exit_t exit_code = OK;
    *new_node = malloc(sizeof(avlt_node_t));
    if (!*new_node)
        exit_code = ALLOC_ERR;
    else
    {
        (*new_node)->value = value;
        (*new_node)->left = NULL;
        (*new_node)->right = NULL;
        (*new_node)->parent = NULL;
        (*new_node)->bfactor = 0;
    }
    return exit_code;
}

exit_t search_avlt_node(avlt_t tree, int value, avlt_node_t **node, int *cmp_cnt)
{
    exit_t exit_code = OK;
    if (tree.root == NULL)
        exit_code = EMPTY_TREE_ERR;
    else
    {
        int is_found = 0;
        avlt_node_t *cur_node = tree.root;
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

exit_t insert_avlt(avlt_t *tree, int value)
{
    exit_t exit_code = OK;
    if (tree->root == NULL)
    {
        exit_code = create_avlt_node(&tree->root, value);
        if (exit_code == OK)
            tree->root->parent = NULL;
    }
    else
    {
        int cmp_cnt = 0;
        exit_code = insert_avlt_node(tree->root, value);
        if (exit_code == OK)
        {
            avlt_node_t *new_node = NULL;
            search_avlt_node(*tree, value, &new_node, &cmp_cnt);
            avlt_node_t *current = new_node;
            while (current != NULL)
            {
                update_bfactor(current);
                
                avlt_node_t *parent_before = current->parent;
                avlt_node_t *balanced = balance_node(current);
                
                if (balanced != current)
                {
                    if (parent_before == NULL)
                    {
                        tree->root = balanced;
                        balanced->parent = NULL;
                    }
                    else if (parent_before->left == current)
                    {
                        parent_before->left = balanced;
                        balanced->parent = parent_before;
                    }
                    else if (parent_before->right == current)
                    {
                        parent_before->right = balanced;
                        balanced->parent = parent_before;
                    }
                    update_bfactor(balanced);
                    if (balanced->left) update_bfactor(balanced->left);
                    if (balanced->right) update_bfactor(balanced->right);
                }
                current = parent_before;
            }
        }
    }      
    return exit_code;
}

static exit_t insert_avlt_node(avlt_node_t *node, int value)
{
    exit_t exit_code = OK;
    if (value < node->value)
    {
        if (node->left == NULL)
        {
            exit_code = create_avlt_node(&node->left, value);
            if (exit_code == OK)
                node->left->parent = node;
        }  
        else
            exit_code = insert_avlt_node(node->left, value);
    }
    else if (value > node->value)
    {
        if (node->right == NULL)
        {
            exit_code = create_avlt_node(&node->right, value);
            if (exit_code == OK)
                node->right->parent = node;
        }
        else
            exit_code = insert_avlt_node(node->right, value);
    } 
    return exit_code;
}

exit_t remove_from_avlt(avlt_t *tree, int value)
{
    exit_t exit_code = OK;
    avlt_node_t *target_node = NULL;
    int cmp_cnt = 0;
    exit_code = search_avlt_node(*tree, value, &target_node, &cmp_cnt);
    if (exit_code == OK)
    {
        avlt_node_t *replacement = remove_avlt_node(tree, target_node);
        avlt_node_t *current = (replacement) ? replacement : target_node->parent;
        while (current != NULL)
        {
            update_bfactor(current);
            avlt_node_t *parent_before = current->parent;
            avlt_node_t *balanced = balance_node(current);
            if (balanced != current)
            {
                if (parent_before == NULL)
                {
                    tree->root = balanced;
                    balanced->parent = NULL;
                }
                else if (parent_before->left == current)
                {
                    parent_before->left = balanced;
                    balanced->parent = parent_before;
                }
                else
                {
                    parent_before->right = balanced;
                    balanced->parent = parent_before;
                }
                update_bfactor(balanced);
                if (balanced->left) 
                    update_bfactor(balanced->left);
                if (balanced->right)
                    update_bfactor(balanced->right);
                current = parent_before;
            }
            else
                current = current->parent;
        }

        if (tree->root != NULL && tree->root->parent != NULL)
            tree->root->parent = NULL;
    }
    return exit_code;
}

static avlt_node_t *remove_avlt_node(avlt_t *tree, avlt_node_t *target_node)
{
    avlt_node_t *result = NULL;
    avlt_node_t *parent_node = target_node->parent;
    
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
        avlt_node_t *child = (target_node->left != NULL) ? target_node->left : target_node->right;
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
        avlt_node_t *parent_max_left = target_node;
        avlt_node_t *max_left = target_node->left; 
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

static avlt_node_t *balance_node(avlt_node_t *node)
{
    avlt_node_t *new_node = node;
    if (node)
    {
        if (node->bfactor > 1)
        {
            if (node->right && node->right->bfactor < 0)
            {
                node->right = rotate_right(node->right);
                if (node->right)
                    node->right->parent = node;
            }
            new_node = rotate_left(node);
        }
        else if (node->bfactor < -1)
        {
            if (node->left && node->left->bfactor > 0)
            {
                node->left = rotate_left(node->left);
                if (node->left)
                    node->left->parent = node;
            }
            new_node = rotate_right(node);
        }
    }
    return new_node;
}

static avlt_node_t *rotate_right(avlt_node_t *node)
{
    avlt_node_t *new_node = node;
    if (node && node->left)
    {
        avlt_node_t *left = node->left;
        avlt_node_t *left_right = left->right;

        left->right = node;
        node->left = left_right;
        new_node = left;

        new_node->parent = node->parent;
        new_node->right = node;
        node->parent = new_node;
        if (left_right != NULL)
            left_right->parent = node;

        update_bfactor(node);
        update_bfactor(new_node);
    }
    return new_node;
}

static avlt_node_t *rotate_left(avlt_node_t *node)
{
    avlt_node_t *new_node = node;
    if (node && node->right)
    {
        avlt_node_t *right = node->right;
        avlt_node_t *right_left = right->left;

        right->left = node;
        node->right = right_left;
        new_node = right;

        new_node->parent = node->parent;
        new_node->left = node;
        node->parent = new_node;
        if (right_left != NULL)
            right_left->parent = node;

        update_bfactor(node);
        update_bfactor(new_node);
    }
    return new_node;
}

static void update_bfactor(avlt_node_t *node)
{
    if (node)
    {
        int left_height = get_height(node->left);
        int right_height = get_height(node->right);
        node->bfactor = right_height - left_height;
    }
}

static int get_height(avlt_node_t *node)
{
    if (node == NULL)
        return 0;
    if (!node->left && !node->right)
        return 1;
    int left_height = 0;
    int right_height = 0;
    if (node->left)
        left_height = get_height(node->left);
    if (node->right)
        right_height = get_height(node->right);
    return 1 + (left_height > right_height ? left_height : right_height);
}
