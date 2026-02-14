#include <stdio.h>
#include "fileop.h"
#include <string.h>
#include "bst_op.h"
#include "avlt_op.h"

#define MAX_NUMS_LIM 1000

exit_t parse_tree_from_file(void *tree, int tree_type, char *filename)
{
    exit_t exit_code = OK;
    if (tree_type == BST)
        ((bst_t*)tree)->root = NULL;
    else if (tree_type == AVLT)
        ((avlt_t*)tree)->root = NULL;
    FILE *file = fopen(filename, "rt");
    if (file == NULL)
        exit_code = FILE_NOT_FOUND;
    else
    {
        int num;
        if (tree_type == BST)
            while (fscanf(file, "%d", &num) == 1 && exit_code == OK)
                exit_code = insert_bst((bst_t *)tree, num);
        else if (tree_type == AVLT)
            while (fscanf(file, "%d", &num) == 1 && exit_code == OK)
                exit_code = insert_avlt((avlt_t *)tree, num);
        if (file)
            fclose(file);
    }
    return exit_code;
}

exit_t add_num_in_file(char *filename, char *args, int value)
{
    exit_t exit_code = OK;
    FILE *file = fopen(filename, args);
    if (!file)
        exit_code = FILE_NOT_FOUND;
    else
    {
        fprintf(file, " %d", value);
        fclose(file);
    }  
    return exit_code;
}

exit_t del_num_from_file(char *filename, char *args, int value)
{
    exit_t exit_code = OK;
    FILE *file = fopen(filename, args);
    if (!file)
        exit_code = FILE_NOT_FOUND;
    else
    {  
        size_t cnt = 0;
        int nums[1000];
        while (fscanf(file, "%d", nums + cnt) == 1 && cnt <= MAX_NUMS_LIM)
            cnt++;
        fclose(file);
        size_t new_cnt = 0;
        for (size_t i = 0; i < cnt; i++)
            if (nums[i] != value)
            {
                nums[new_cnt] = nums[i];
                new_cnt++;
            }
        file = fopen(filename, "wt");
        for (size_t i = 0; i < new_cnt; i++)
            fprintf(file, "%d ", nums[i]);
        fclose(file);
    }
    return exit_code;
}

exit_t input_filename(char *filename)
{
    exit_t exit_code = OK;
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    
    if (fgets(filename, BUF_SIZE + 1, stdin) == NULL || filename[0] == '\0')
        exit_code = INVALID_FILE_NAME;
    else
    {
        size_t len = strlen(filename);
        if (len > 0 && filename[len - 1] == '\n')
            filename[len - 1] = '\0';          
    }
    return exit_code;
}

exit_t parse_hash_open_from_file(hash_open_t *table, char *filename, size_t (*hash_func)(int, size_t), hash_stats_t *stats)
{
    exit_t exit_code = OK;
    clear_hash_open(table);
    FILE *file = fopen(filename, "rt");
    if (file == NULL)
        exit_code = FILE_NOT_FOUND;
    else
    {
        int num;
        while (fscanf(file, "%d", &num) == 1 && exit_code == OK)
            exit_code = insert_hash_open(table, num, hash_func, stats, 1);
        if (file)
            fclose(file);
    }
    return exit_code;
}

exit_t parse_hash_chain_from_file(hash_chain_t *table, char *filename, size_t (*hash_func)(int, size_t), hash_stats_t *stats)
{
    exit_t exit_code = OK;
    clear_hash_chain(table);
    FILE *file = fopen(filename, "rt");
    if (file == NULL)
        exit_code = FILE_NOT_FOUND;
    else
    {
        int num;
        while (fscanf(file, "%d", &num) == 1 && exit_code == OK)
            exit_code = insert_hash_chain(table, num, hash_func, stats, 1);
        if (file)
            fclose(file);
    }
    return exit_code;
}
