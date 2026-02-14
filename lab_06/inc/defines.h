#ifndef DEFINES_H
#define DEFINES_H

#define BUF_SIZE 256

typedef enum exit_t
{
    OK,
    ALLOC_NODE_ERR,
    EMPTY_TREE_ERR,
    NODE_NOT_FOUND,
    MENU_ERR,
    INVALID_FILE_NAME,
    FILE_NOT_FOUND,
    INVALID_ELEM
} exit_t;

#endif
