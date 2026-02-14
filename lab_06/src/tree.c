#include "tree.h"
#include <stdlib.h>

#define BUF 256

static void free_tree_node(node_t *node);
static void tree_node_traversal_prefix(node_t *node);
static void tree_node_traversal_infix(node_t *node, int mode);
static void tree_node_traversal_postfix(node_t *node);
static exit_t insert_tree_node(node_t *node, int value);
static node_t *remove_tree_node(tree_t *tree, node_t *target_node, node_t *parent_node, int pos);
static void print_tree_node(node_t *node, const char *prefix, int is_left);
static void count_nodes_on_level(node_t *node, int *nodes_cnt, int level);
static void count_tree_height_level(node_t *node, int *cur_height);

void init_tree(tree_t *tree)
{
    if (tree)
        tree->root = NULL;
}

void free_tree(tree_t *tree)
{
    if (tree)
    {
        free_tree_node(tree->root);
        tree->root = NULL;
    }
}

static void free_tree_node(node_t *node)
{
    if (node)
    {
        free_tree_node(node->left);
        free_tree_node(node->right);
        free(node);
    }
}

exit_t create_node(node_t **new_node, int value)
{
    exit_t exit_code = OK;
    *new_node = malloc(sizeof(node_t));
    if (!*new_node)
        exit_code = ALLOC_NODE_ERR;
    else
    {
        (*new_node)->value = value;
        (*new_node)->left = NULL;
        (*new_node)->right = NULL;
    }
    return exit_code;
}

void tree_traversal_prefix(tree_t tree)
{
    if (tree.root == NULL)
        puts("Пустое дерево.");
    else
    {
        puts("Префиксный обход дерева:");
        tree_node_traversal_prefix(tree.root);
        puts("");
    }
}

static void tree_node_traversal_prefix(node_t *node)
{
    if (node != NULL)
    {
        printf("%d ", node->value);
        tree_node_traversal_prefix(node->left);
        tree_node_traversal_prefix(node->right);
    }
}

void tree_traversal_infix(tree_t tree, int mode)
{
    if (tree.root == NULL)
        puts("Пустое дерево.");
    else
    {   
        if (mode == PRINT)
        {
            puts("Инфиксный обход дерева:");
            tree_node_traversal_infix(tree.root, PRINT);
            puts("");
        }
        else
            tree_node_traversal_infix(tree.root, NO_PRINT);
    }
}

static void tree_node_traversal_infix(node_t *node, int mode)
{
    if (node != NULL)
    {
        tree_node_traversal_infix(node->left, mode);
        if (mode == PRINT)
            printf("%d ", node->value);
        tree_node_traversal_infix(node->right, mode);
    }
}

void tree_traversal_postfix(tree_t tree)
{
    if (tree.root == NULL)
        puts("Пустое дерево.");
    else
    {
        puts("Постфиксный обход дерева:");
        tree_node_traversal_postfix(tree.root);
        puts("");
    }
}

static void tree_node_traversal_postfix(node_t *node)
{
    if (node != NULL)
    {
        tree_node_traversal_postfix(node->left);
        tree_node_traversal_postfix(node->right);
        printf("%d ", node->value);
    }
}

exit_t search_tree_node(tree_t tree, int value, node_t **node, node_t **parent_node, int *pos)
{
    exit_t exit_code = OK;
    if (tree.root == NULL)
        exit_code = EMPTY_TREE_ERR;
    else
    {
        int is_found = 0;
        int iter = 0;
        node_t *cur_parent_node = NULL;
        node_t *cur_node = tree.root;
        int cur_pos;
        while (!is_found && cur_node != NULL)
        {
            if (value == cur_node->value)
            {
                is_found = 1;
                *parent_node = cur_parent_node;
                *node = cur_node;
                *pos = cur_pos;
            }
            else if (value < cur_node->value)
            {
                cur_parent_node = cur_node;
                cur_node = cur_node->left;
                cur_pos = 0;
            }
            else if (value > cur_node->value)
            {
                cur_parent_node = cur_node;
                cur_node = cur_node->right;
                cur_pos = 1;
            }
            iter++;
        }
        if (!is_found)
        {
            *node = NULL;
            *parent_node = NULL;
            *pos = 0;
            exit_code = NODE_NOT_FOUND;
        }
    }
    return exit_code;
}

exit_t insert_tree(tree_t *tree, int value)
{
    exit_t exit_code = OK;
    if (tree->root == NULL)
        exit_code = create_node(&tree->root, value);
    else
        exit_code = insert_tree_node(tree->root, value);
    return exit_code;
}

static exit_t insert_tree_node(node_t *node, int value)
{
    exit_t exit_code = OK;
    if (value < node->value)
    {
        if (node->left == NULL)
            exit_code = create_node(&node->left, value);
        else
            exit_code = insert_tree_node(node->left, value);
    }
    else if (value > node->value)
    {
        if (node->right == NULL)
            exit_code = create_node(&node->right, value);
        else
            exit_code = insert_tree_node(node->right, value);
    }
    return exit_code;
}

exit_t remove_tree(tree_t *tree, int value)
{
    exit_t exit_code = OK;
    node_t *target_node = NULL;
    node_t *parent_target_node = NULL;
    int pos;
    exit_code = search_tree_node(*tree, value, &target_node, &parent_target_node, &pos);
    if (exit_code == OK)
        remove_tree_node(tree, target_node, parent_target_node, pos);
    return exit_code;
}

static node_t *remove_tree_node(tree_t *tree, node_t *target_node, node_t *parent_node, int pos)
{
    node_t *result = NULL;
    if (target_node->left == NULL && target_node->right == NULL)
    {
        if (!parent_node)
            tree->root = NULL;
        else
        {
            if (pos == 0)
                parent_node->left = NULL;
            else if (pos == 1)
                parent_node->right = NULL;
        }
        free(target_node);
        result = NULL;
    }
    else if (target_node->left == NULL || target_node->right == NULL)
    {
        node_t *child = (target_node->left != NULL) ? target_node->left : target_node->right;
        if (!parent_node)
            tree->root = child;
        else
        {
            if (pos == 0)
                parent_node->left = child;
            else if (pos == 1)
                parent_node->right = child;
        }
        free(target_node);
        result = child;
    }
    else
    {
        node_t *parent_max_left = target_node;
        node_t *max_left = target_node->left;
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
            if (pos == 0)
                parent_node->left = max_left;
            else
                parent_node->right = max_left;
        }
        free(target_node);
        result = max_left;
    }
    return result;
}

void print_tree(tree_t *tree)
{
    if (!tree->root)
        puts("Дерево пустое.");
    else
    {
        puts("Дерево:");
        print_tree_node(tree->root, "", 0);
    }
}

static void print_tree_node(node_t *node, const char *prefix, int is_left)
{

    printf("%s", prefix);
    printf("%s", is_left ? "├── " : "└── ");

    if (node == NULL)
        printf("∅\n");
    else
    {
        printf("%d\n", node->value);
    
        char new_prefix[BUF];
        snprintf(new_prefix, sizeof(new_prefix), "%s%s", prefix, is_left ? "│   " : "    ");
    
        print_tree_node(node->right, new_prefix, 1);
        print_tree_node(node->left, new_prefix, 0); 
    }  
}

exit_t count_tree_level_nodes(tree_t *tree, int **nodes_cnt, size_t *len)
{
    exit_t exit_code = OK;
    int height;
    exit_code = count_tree_height(tree, &height);
    *nodes_cnt = calloc(height, sizeof(int));
    *len = height;
    if (!*nodes_cnt)
        exit_code = ALLOC_NODE_ERR;
    else
        count_nodes_on_level(tree->root, *nodes_cnt, 0);
    return exit_code;
}

static void count_nodes_on_level(node_t *node, int *nodes_cnt, int level)
{
    nodes_cnt[level]++;
    if (node->left)
        count_nodes_on_level(node->left, nodes_cnt, level + 1); 
    if (node->right)
        count_nodes_on_level(node->right, nodes_cnt, level + 1);
}

exit_t count_tree_height(tree_t *tree, int *height)
{
    exit_t exit_code = OK;
    if (tree->root == NULL)
        exit_code = EMPTY_TREE_ERR;
    else
        count_tree_height_level(tree->root, height); 
    return exit_code;
}

static void count_tree_height_level(node_t *node, int *cur_height)
{
    if (node == NULL)
        *cur_height = 0;
    else
    {
        int cur_height_left = 0;
        int cur_height_right = 0;
        if (node->left)
            count_tree_height_level(node->left, &cur_height_left);
        if (node->right)
            count_tree_height_level(node->right, &cur_height_right);
        *cur_height = ((cur_height_left > cur_height_right) ? cur_height_left : cur_height_right) + 1;
    }
}
