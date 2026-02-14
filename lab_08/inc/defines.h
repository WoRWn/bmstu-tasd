#ifndef DEFINES_H
#define DEFINES_H

typedef enum exit_t
{
    OK,
    ALLOC_ERR,
    INVALID_FILE,
    INVALID_FILE_DATA,
    INVALID_GRAPH_EDGE,
    DUPLICATE_EDGE_ERR,
    EDGE_NOT_FOUND,
    INVALID_MENU_CMD,
    EMPTY_GRAPH_ERR,
    INVALID_DOT
} exit_t;

#endif
