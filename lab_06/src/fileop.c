#include <stdio.h>
#include "defines.h" 
#include "fileop.h"
#include <string.h>

exit_t parse_tree_from_file(tree_t *tree, char *filename)
{
    exit_t exit_code = OK;
    FILE *file = fopen(filename, "rt");
    if (file == NULL)
        exit_code = FILE_NOT_FOUND;
    else
    {
        int num;
        while (fscanf(file, "%d", &num) == 1 && exit_code == OK)
            exit_code = insert_tree(tree, num);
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
