#ifndef FILEOP_H
#define FILEOP_H
#include "tree.h"
#include <stdio.h>

exit_t parse_tree_from_file(tree_t *tree, char *filename);
exit_t input_filename(char *filename);
exit_t add_num_in_file(char *filename, char *args, int value);

#endif
