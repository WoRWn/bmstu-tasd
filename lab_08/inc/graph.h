#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include "defines.h"

#define MIN_GRAPH_SIZE 10

typedef struct {
    int **adj_mtx;      
    int max_dot;  
    size_t capacity;     
} graph_t;

void init_graph(graph_t *graph);
exit_t alloc_graph(graph_t *graph);
void free_graph(graph_t *graph);
exit_t parse_graph_from_file(FILE *file, graph_t *graph);
exit_t add_graph_edge(graph_t *graph, int src, int dst);
exit_t remove_graph_edge(graph_t *graph, int src, int dst);
void visualize_graph(graph_t *graph, char *name);
exit_t find_unreachable_dots(graph_t *graph, int start, int *visited);

#endif
