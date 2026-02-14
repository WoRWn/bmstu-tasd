#include <stdio.h>
#include "tree_io.h"
#include "defines.h"
#include "bst_op.h"
#include "avlt_op.h"
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

#define BUF 256

static void print_tree_node(void *node, int node_type, const char *prefix, int is_left);
static void print_debug_node(void *node, int node_type, const char *prefix, int is_left);
static void generate_dot(void *node, int node_type, FILE *file);

void print_tree(void *tree, int tree_type)
{
    if (tree_type == BST)
    {
        if (!((bst_t *)tree)->root)
            puts("Дерево пустое.");
        else
        {
            puts("Дерево:");
            print_tree_node(((bst_t *)tree)->root, BST, "", 0);
        }
    }
    else if (tree_type == AVLT)
    {
        if (!((avlt_t *)tree)->root)
            puts("Дерево пустое.");
        else
        {
            puts("Дерево:");
            print_tree_node(((avlt_t *)tree)->root, AVLT, "", 0);
        }
    }
}

static void print_tree_node(void *node, int node_type, const char *prefix, int is_left)
{

    printf("%s", prefix);
    printf("%s", is_left ? "├── " : "└── ");

    if (node == NULL)
        printf("∅\n");
    else
    {
        if (node_type == BST)
        {
            printf("%d\n", ((bst_node_t *)node)->value);
    
            char new_prefix[BUF];
            snprintf(new_prefix, sizeof(new_prefix), "%s%s", prefix, is_left ? "│   " : "    ");
    
            print_tree_node(((bst_node_t *)node)->right, BST, new_prefix, 1);
            print_tree_node(((bst_node_t *)node)->left, BST, new_prefix, 0); 
        }
        else if (node_type == AVLT)
        {
            printf("%d\n", ((avlt_node_t *)node)->value);
    
            char new_prefix[BUF];
            snprintf(new_prefix, sizeof(new_prefix), "%s%s", prefix, is_left ? "│   " : "    ");
    
            print_tree_node(((avlt_node_t *)node)->right, AVLT, new_prefix, 1);
            print_tree_node(((avlt_node_t *)node)->left, AVLT, new_prefix, 0); 
        }
    }  
}

void print_tree_debug(void *tree, int tree_type)
{
    if (tree_type == BST)
    {
        bst_t *bst_tree = (bst_t *)tree;
        if (!bst_tree->root)
            puts("Дерево пустое.");
        else
        {
            puts("Дерево (структура BST):");
            print_debug_node(bst_tree->root, BST, "", 0);
        }
    }
    else if (tree_type == AVLT)
    {
        avlt_t *avlt_tree = (avlt_t *)tree;
        if (!avlt_tree->root)
            puts("Дерево пустое.");
        else
        {
            puts("Дерево (структура AVL):");
            print_debug_node(avlt_tree->root, AVLT, "", 0);
        }
    }
}

static void print_debug_node(void *node, int node_type, const char *prefix, int is_left)
{
    printf("%s", prefix);
    printf("%s", is_left ? "├── " : "└── ");

    if (node == NULL)
    {
        printf("∅\n");
    }
    else
    {
        if (node_type == BST)
        {
            bst_node_t *bst_node = (bst_node_t *)node;
            printf("%d", bst_node->value);
            
            if (bst_node->parent)
                printf(" (parent: %d)", bst_node->parent->value);
            else
                printf(" (parent: none)");
                
            if (bst_node->left)
                printf(" [left: %d]", bst_node->left->value);
            else
                printf(" [left: ∅]");
                
            if (bst_node->right)
                printf(" [right: %d]", bst_node->right->value);
            else
                printf(" [right: ∅]");
                
            printf("\n");
    
            char new_prefix[BUF];
            snprintf(new_prefix, sizeof(new_prefix), "%s%s", prefix, is_left ? "│   " : "    ");
    
            print_debug_node(bst_node->right, BST, new_prefix, 1);
            print_debug_node(bst_node->left, BST, new_prefix, 0);
        }
        else if (node_type == AVLT)
        {
            avlt_node_t *avlt_node = (avlt_node_t *)node;
            printf("%d", avlt_node->value);
            
            if (avlt_node->parent)
                printf(" (parent: %d)", avlt_node->parent->value);
            else
                printf(" (parent: none)");
                
            if (avlt_node->left)
                printf(" [left: %d]", avlt_node->left->value);
            else
                printf(" [left: ∅]");
                
            if (avlt_node->right)
                printf(" [right: %d]", avlt_node->right->value);
            else
                printf(" [right: ∅]");
                
            printf(" (bf: %d)", avlt_node->bfactor);
            printf("\n");
    
            char new_prefix[BUF];
            snprintf(new_prefix, sizeof(new_prefix), "%s%s", prefix, is_left ? "│   " : "    ");
    
            print_debug_node(avlt_node->right, AVLT, new_prefix, 1);
            print_debug_node(avlt_node->left, AVLT, new_prefix, 0);
        }
    }
}

void visualize_tree(void *tree, int tree_type, const char *filename)
{
    if (!tree)
        puts("Ошибка визуализации: пустое дерево.");
    else
    {
        if (tree_type == BST && ((bst_t *)tree)->root == NULL)
            puts("Ошибка визуализации: пустое дерево.");
        else if (tree_type == AVLT && ((avlt_t *)tree)->root == NULL)
            puts("Ошибка визуализации: пустое дерево.");
        else
        {
            char dot_filename[256];
            char png_filename[256];
            char temp_name[128];
            char command[1024];
            int counter = 0;

            snprintf(png_filename, sizeof(png_filename), "%s.png", filename);
            strcpy(temp_name, filename); 
    
            while (access(png_filename, F_OK) == 0) 
            {
                counter++;
                snprintf(png_filename, sizeof(png_filename), "new_%s_%d.png", temp_name, counter);
            }

            if (counter == 0) 
            {
                snprintf(dot_filename, sizeof(dot_filename), "%s.dot", filename);
                snprintf(png_filename, sizeof(png_filename), "%s.png", filename);
            } 
            else 
            {
                snprintf(dot_filename, sizeof(dot_filename), "new_%s_%d.dot", temp_name, counter);
                snprintf(png_filename, sizeof(png_filename), "new_%s_%d.png", temp_name, counter);
            }
            snprintf(command, sizeof(command), "dot -Tpng %s -o %s", dot_filename, png_filename);

            FILE* dot_file = fopen(dot_filename, "w");
            if (dot_file != NULL) 
            {
                fprintf(dot_file, "digraph BST {\n");
                fprintf(dot_file, "  node [shape=circle, style=filled, fillcolor=lightblue];\n");
                fprintf(dot_file, "  edge [color=blue];\n");
                if (tree_type == BST)
                    generate_dot(((bst_t *)tree)->root, BST, dot_file);
                else if (tree_type == AVLT)
                    generate_dot(((avlt_t *)tree)->root, AVLT, dot_file);
                fprintf(dot_file, "}\n");
                fclose(dot_file);
                    
                sprintf(command, "dot -Tpng %s -o %s", dot_filename, png_filename);
                int result = system(command);
        
                if (result == 0) 
                {
                    printf("Дерево было визуализировано в файле: %s\n", png_filename);
                    remove(dot_filename);
                } 
            }
        }
    }
}

static void generate_dot(void *node, int node_type, FILE *file)
{
    if (node && node_type == BST)
    {
        fprintf(file, "  %d [label=\"%d\"];\n", ((bst_node_t *)node)->value, ((bst_node_t *)node)->value);
        if (((bst_node_t *)node)->left != NULL) 
        {
            fprintf(file, "  %d -> %d [label=\"L\"];\n", ((bst_node_t *)node)->value, ((bst_node_t *)node)->left->value);
            generate_dot((void *)(((bst_node_t *)node)->left), BST, file);
        }
        
        if (((bst_node_t *)node)->right != NULL) 
        {
            fprintf(file, "  %d -> %d [label=\"R\"];\n", ((bst_node_t *)node)->value, ((bst_node_t *)node)->right->value);
            generate_dot((void *)(((bst_node_t *)node)->right), BST, file);
        }
    }
    else if (node && node_type == AVLT)
    {
        fprintf(file, "  %d [label=\"%d\"];\n", ((avlt_node_t *)node)->value, ((avlt_node_t *)node)->value);
        if (((avlt_node_t *)node)->left != NULL) 
        {
            fprintf(file, "  %d -> %d [label=\"L\"];\n", ((avlt_node_t *)node)->value, ((avlt_node_t *)node)->left->value);
            generate_dot(((avlt_node_t *)node)->left, AVLT, file);
        }
        
        if (((avlt_node_t *)node)->right != NULL) 
        {
            fprintf(file, "  %d -> %d [label=\"R\"];\n", ((avlt_node_t *)node)->value, ((avlt_node_t *)node)->right->value);
            generate_dot(((avlt_node_t *)node)->right, AVLT, file);
        }
    }
}
