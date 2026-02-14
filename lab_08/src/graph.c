#include "defines.h"
#include "graph.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static exit_t realloc_graph(graph_t *graph);
static void update_max_dot(graph_t *graph);
static void clear_graph(graph_t *graph);
static void dfs_recurcive(graph_t *graph, int cur_dot, int *visited);

void init_graph(graph_t *graph)
{
    graph->adj_mtx = NULL;
    graph->max_dot = -1;
    graph->capacity = MIN_GRAPH_SIZE;
}

exit_t alloc_graph(graph_t *graph)
{
    exit_t exit_code = OK;
    graph->adj_mtx = malloc(graph->capacity * sizeof(int *) + graph->capacity * graph->capacity * sizeof(int));
    if (!graph->adj_mtx)
        exit_code = ALLOC_ERR;
    else
    {
        int *data = (int *)(graph->adj_mtx + graph->capacity);
        for (size_t i = 0; i < graph->capacity; i++)
            graph->adj_mtx[i] = data + i * graph->capacity;
        for (size_t i = 0; i < graph->capacity; i++)
            for (size_t j = 0; j < graph->capacity; j++)
                graph->adj_mtx[i][j] = 0;
    }
    return exit_code;
}

void free_graph(graph_t *graph)
{
    if (graph && graph->adj_mtx)
        free(graph->adj_mtx);
    if (graph)
    {
        graph->adj_mtx = NULL;
        graph->max_dot = -1;
        graph->capacity = 0;
    }
}

static void clear_graph(graph_t *graph)
{
    for (size_t i = 0; i < graph->capacity; i++)
        for (size_t j = 0; j < graph->capacity; j++)
            graph->adj_mtx[i][j] = 0;
    graph->max_dot = -1;
}

exit_t parse_graph_from_file(FILE *file, graph_t *graph)
{
    exit_t exit_code = OK;
    if (file && graph)
    {
        clear_graph(graph);
        int src, dst;
        int scan_result;
        while ((scan_result = fscanf(file, "%d%d", &src, &dst)) == 2 && exit_code == OK)
        {
            if (src < 0 || dst < 0)
                exit_code = INVALID_FILE_DATA;
            else if (exit_code == OK)
                exit_code = add_graph_edge(graph, src, dst);
        }
        if (scan_result != 2 && scan_result != EOF)
            exit_code = INVALID_FILE_DATA;
    }
    else
        exit_code = INVALID_FILE_DATA;
    return exit_code;
}

exit_t add_graph_edge(graph_t *graph, int src, int dst)
{
    exit_t exit_code = OK;
    if (src >= (int)graph->capacity || dst >= (int)graph->capacity)
        exit_code = realloc_graph(graph);
    if (exit_code == OK)
    {
        if (graph->adj_mtx[src][dst] == 1)
            exit_code = DUPLICATE_EDGE_ERR;
        else
        {
            graph->adj_mtx[src][dst] = 1;
            update_max_dot(graph);
        }     
    }
    return exit_code;
}

exit_t remove_graph_edge(graph_t *graph, int src, int dst)
{
    exit_t exit_code = OK;
    if (graph->max_dot == -1)
        exit_code = EMPTY_GRAPH_ERR;
    else if (src > graph->max_dot || dst > graph->max_dot)
        exit_code = EDGE_NOT_FOUND;
    else if (graph->adj_mtx[src][dst] != 1)
        exit_code = EDGE_NOT_FOUND;
    else
    {
        graph->adj_mtx[src][dst] = 0;
        update_max_dot(graph);
    }
    return exit_code;
}

void visualize_graph(graph_t *graph, char *name)
{
    if (graph && name && graph->max_dot >= 0)
    {
        char dot_filename[50];
        char png_filename[50];
        sprintf(dot_filename, "%s.dot", name);
        sprintf(png_filename, "%s.png", name);
        FILE *f = fopen(dot_filename, "w");
        if (f)
        {
            fprintf(f, "digraph G {\n");
            fprintf(f, "  rankdir=LR;\n");
            fprintf(f, "  node [shape=circle];\n");
            for (size_t i = 0; i < (size_t)graph->max_dot; i++)
            {
                for (size_t j = 0; j <= (size_t)graph->max_dot; j++)
                    fprintf(f, "  %zu [label=\"%zu\"];\n", i, i);
            }
            for (size_t i = 0; i <= (size_t)graph->max_dot; i++)
                for (size_t j = 0; j <= (size_t)graph->max_dot; j++)
                    if (graph->adj_mtx[i][j] == 1)
                        fprintf(f, "  %zu -> %zu;\n", i, j);
            fprintf(f, "}\n");
            fclose(f);
            char cmd[512];
            sprintf(cmd, "dot -Tpng %s -o %s", dot_filename, png_filename);
            int result = system(cmd);
            if (result == 0)
            {
                printf("Граф визуализирован: %s\n", png_filename);
                remove(dot_filename);
            }
        }
    }
    else
        printf("Пустой граф.\n");
}

exit_t find_unreachable_dots(graph_t *graph, int start, int *visited)
{
    exit_t exit_code = OK;
    if (graph->max_dot < 0)
        exit_code = EMPTY_GRAPH_ERR;
    else if (start > graph->max_dot)
        exit_code = INVALID_DOT;
    else
    {
        visited = calloc(graph->max_dot, sizeof(int));
        if (!visited)
            exit_code = ALLOC_ERR;
        else
            dfs_recurcive(graph, start, visited);
        if (exit_code == OK)
        {
            int flag = 0;
            printf("Вершины, недостижимые из вершины %d:\n", start);
            for (size_t i = 0; i < (size_t)graph->max_dot; i++)
                if (!visited[i])
                {
                    printf("%zu ", i);
                    flag = 1;
                }
            if (!flag)
                printf("Нет таких вершин.");
            printf("\n");
        }
    }
    return exit_code;
}

static void dfs_recurcive(graph_t *graph, int cur_dot, int *visited)
{
    visited[cur_dot] = 1;
    for (size_t i = 0; i < (size_t)graph->max_dot; i++)
        if (graph->adj_mtx[cur_dot][i] == 1 && !visited[i])
            dfs_recurcive(graph, i, visited);
}

static exit_t realloc_graph(graph_t *graph)
{
    exit_t exit_code = OK;

    size_t old_capacity = graph->capacity;
    int **old_mtx = graph->adj_mtx;

    graph->capacity = graph->capacity + MIN_GRAPH_SIZE;
    graph->adj_mtx = NULL;
    exit_code = alloc_graph(graph);
    if (exit_code == OK)
    {   
        if (old_mtx && graph->max_dot >= 0)
            for (size_t i = 0; i < old_capacity; i++)
                for (size_t j = 0; j < old_capacity; j++)
                    graph->adj_mtx[i][j] = old_mtx[i][j];
                    
        
        if (old_mtx)
            free(old_mtx);
    }
    return exit_code;
}

static void update_max_dot(graph_t *graph)
{
    int max_dot = -1;
    for (size_t i = 0; i < graph->capacity; i++)
        for (size_t j = 0; j < graph->capacity; j++)
            if (graph->adj_mtx[i][j] == 1)
            {
                if ((int)i > max_dot)
                    max_dot = i;
                if ((int)j > max_dot)
                    max_dot = j;
            }
    graph->max_dot = max_dot;
}
