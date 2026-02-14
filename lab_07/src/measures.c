#define _POSIX_C_SOURCE 199309L
#include "measures.h"
#include "bst_op.h"
#include "avlt_op.h"
#include "hash_open.h"
#include "hash_chain.h"
#include "defines.h"
#include "fileop.h"
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include "hash_funcs.h"
#include <string.h>

#define ITERS 1000

#define NUM_FILES 9
size_t file_sizes[NUM_FILES] = { 10, 25, 50, 75, 100, 250, 500, 750, 1000 };

exit_t measure_all_structures_search(void);
exit_t measure_all_structures_memory(void);

static exit_t load_values_from_file(const char *filename, int **values, size_t *count);
static exit_t load_values_to_structure(const char *filename, bst_t *bst, avlt_t *avlt, 
                                       hash_open_t *hash_open, hash_chain_t *hash_chain,
                                       size_t (*hash_func)(int, size_t), hash_stats_t *stats_open, 
                                       hash_stats_t *stats_chain);
static void print_performance_table_header(const char *title);
static void print_performance_row(size_t size, const char *structure_name, 
                                 double time_ns, double cmp_count, int is_first);
static void print_memory_table_header(void);
static void print_memory_row(size_t size, const char *structure_name, size_t bytes, int is_first, int is_hash, size_t cap);


exit_t measures(void)
{
    exit_t exit_code = OK;
    exit_code = measure_all_structures_search();
    if (exit_code != OK) return exit_code;
    
    printf("\n\n");
    
    exit_code = measure_all_structures_memory();
    
    return exit_code;
}

exit_t measure_all_structures_search(void)
{
    exit_t exit_code = OK;
    struct timespec start, end;
    print_performance_table_header("ВРЕМЯ ПОИСКА ЭЛЕМЕНТОВ");
    
    for (size_t i = 0; i < NUM_FILES && exit_code == OK; i++)
    {
        char filename[50];
        snprintf(filename, sizeof(filename), "%zu.txt", file_sizes[i]);
        
        FILE *test_file = fopen(filename, "r");
        if (!test_file)
        {
            printf("│ %14zu │ Файл не найден: %-40s │\n", file_sizes[i], filename);
            if (i < NUM_FILES - 1)
                printf("├──────────────────┼──────────────────────────────────────────────────────────────┤\n");
            continue;
        }
        fclose(test_file);
        
        bst_t bst = { 0 };
        avlt_t avlt = { 0 };
        hash_open_t hash_open = { 0 };
        hash_chain_t hash_chain = { 0 };
        hash_stats_t stats_open = { 0 }, stats_chain = { 0 };
        stats_open.func = hash_func_del;
        stats_chain.func = hash_func_del;
        
        init_bst(&bst);
        init_avlt(&avlt);
        init_hash_open(&hash_open, &stats_open);
        init_hash_chain(&hash_chain, &stats_chain);
        
        exit_code = load_values_to_structure(filename, &bst, &avlt, &hash_open, 
                                            &hash_chain, hash_func_del, &stats_open, 
                                            &stats_chain);
        
        if (exit_code == OK)
        {
            int *values = NULL;
            size_t count = 0;
            exit_code = load_values_from_file(filename, &values, &count);
            
            if (exit_code == OK && count > 0)
            {
                double sum_time = 0.0;
                int total_cmp = 0;
                
                for (size_t iter = 0; iter < ITERS && exit_code == OK; iter++)
                {
                    for (size_t j = 0; j < count && exit_code == OK; j++)
                    {
                        int search_value = values[rand() % count];
                        bst_node_t *found = NULL;
                        int cmp_cnt = 0;
                        
                        clock_gettime(CLOCK_MONOTONIC_RAW, &start);
                        search_bst_node(bst, search_value, &found, &cmp_cnt);
                        clock_gettime(CLOCK_MONOTONIC_RAW, &end);
                        
                        sum_time += (end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec);
                        total_cmp += cmp_cnt;
                    }
                }
                
                if (exit_code == OK && ITERS > 0 && count > 0)
                {
                    double avg_time = sum_time / (ITERS * count);
                    double avg_cmp = (double)total_cmp / (ITERS * count);
                    print_performance_row(file_sizes[i], "Бинарное дерево    ", avg_time, avg_cmp, 1);
                }
                
                sum_time = 0.0;
                total_cmp = 0;
                
                for (size_t iter = 0; iter < ITERS && exit_code == OK; iter++)
                {
                    for (size_t j = 0; j < count && exit_code == OK; j++)
                    {
                        int search_value = values[rand() % count];
                        avlt_node_t *found = NULL;
                        int cmp_cnt = 0;
                        
                        clock_gettime(CLOCK_MONOTONIC_RAW, &start);
                        search_avlt_node(avlt, search_value, &found, &cmp_cnt);
                        clock_gettime(CLOCK_MONOTONIC_RAW, &end);
                        
                        sum_time += (end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec);
                        total_cmp += cmp_cnt;
                    }
                }
                
                if (exit_code == OK && ITERS > 0 && count > 0)
                {
                    double avg_time = sum_time / (ITERS * count);
                    double avg_cmp = (double) total_cmp / (ITERS * count);
                    print_performance_row(file_sizes[i], "AVL дерево         ", avg_time, avg_cmp, 0);
                }
                
                sum_time = 0.0;
                total_cmp = 0;
                
                for (size_t iter = 0; iter < ITERS && exit_code == OK; iter++)
                {
                    for (size_t j = 0; j < count && exit_code == OK; j++)
                    {
                        int search_value = values[rand() % count];
                        size_t found_pos = 0;
                        hash_stats_t search_stats;
                        search_stats.cmp_cnt = 0;
                        
                        clock_gettime(CLOCK_MONOTONIC_RAW, &start);
                        search_hash_open(&hash_open, search_value, stats_open.func, &found_pos, &search_stats);
                        clock_gettime(CLOCK_MONOTONIC_RAW, &end);
                        
                        sum_time += (end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec);
                        total_cmp += search_stats.cmp_cnt;
                    }
                }
                
                if (exit_code == OK && ITERS > 0 && count > 0)
                {
                    double avg_time = sum_time / (ITERS * count);
                    double avg_cmp = (double) total_cmp / (ITERS * count);
                    print_performance_row(file_sizes[i], "Хеш-таблица (откр.)", avg_time, avg_cmp, 0);
                }
                
                sum_time = 0.0;
                total_cmp = 0;
                
                for (size_t iter = 0; iter < ITERS && exit_code == OK; iter++)
                {
                    for (size_t j = 0; j < count && exit_code == OK; j++)
                    {
                        int search_value = values[rand() % count];
                        size_t found_pos = 0;
                        hash_stats_t search_stats;
                        search_stats.cmp_cnt = 0;
                        
                        clock_gettime(CLOCK_MONOTONIC_RAW, &start);
                        search_hash_chain(&hash_chain, search_value, stats_chain.func, &found_pos, &search_stats);
                        clock_gettime(CLOCK_MONOTONIC_RAW, &end);
                        
                        sum_time += (end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec);
                        total_cmp += search_stats.cmp_cnt;
                    }
                }
                
                if (exit_code == OK && ITERS > 0 && count > 0)
                {
                    double avg_time = sum_time / (ITERS * count);
                    double avg_cmp = ((double) total_cmp) / (ITERS * count);
                    print_performance_row(file_sizes[i], "Хеш-таблица (цеп.) ", avg_time, avg_cmp, 0);
                }
                
                free(values);
            }
            
            free_bst(&bst);
            free_avlt(&avlt);
            free_hash_open(&hash_open);
            free_hash_chain(&hash_chain);
        }
        
        if (i < NUM_FILES - 1 && exit_code == OK)
            printf("├────────────────┼─────────────────────┼────────────────────────────────────────────┤\n");
    }
    
    printf("└────────────────┴─────────────────────┴────────────────────────────────────────────┘\n");
    
    return exit_code;
}

exit_t measure_all_structures_memory(void)
{
    exit_t exit_code = OK;
    
    print_memory_table_header();
    
    for (size_t i = 0; i < NUM_FILES; i++)
    {
        char filename[50];
        snprintf(filename, sizeof(filename), "%zu.txt", file_sizes[i]);
        
        FILE *file = fopen(filename, "rb");
        if (file)
        {
            // fseek(file, 0, SEEK_END);
            // size_t file_size = ftell(file);
            // fclose(file);

            bst_t bst;
            avlt_t avlt;
            hash_open_t hash_open;
            hash_chain_t hash_chain;
            hash_stats_t stats_open, stats_chain;
            stats_open.func = hash_func_del;
            stats_chain.func = hash_func_del;
            
            init_bst(&bst);
            init_avlt(&avlt);
            init_hash_open(&hash_open, &stats_open);
            init_hash_chain(&hash_chain, &stats_chain);
            load_values_to_structure(filename, &bst, &avlt, &hash_open, 
                                    &hash_chain, hash_func_del, &stats_open, 
                                    &stats_chain);
            
            size_t bst_size = sizeof(bst_t) + file_sizes[i] * sizeof(bst_node_t);
            size_t avlt_size = sizeof(avlt_t) + file_sizes[i] * sizeof(avlt_node_t);
            size_t hash_open_size = sizeof(hash_open_t) + hash_open.capacity * sizeof(hash_open_slot_t);
            size_t hash_chain_base = sizeof(hash_chain_t) + hash_chain.capacity * sizeof(hash_chain_slot_t);
            size_t hash_chain_nodes = file_sizes[i] * sizeof(node_t);
            size_t hash_chain_total = hash_chain_base + hash_chain_nodes;
            
            // print_memory_row(file_sizes[i], "Файл               ", file_size, 1);
            print_memory_row(file_sizes[i], "Бинарное дерево    ", bst_size, 1, 0, 0);
            print_memory_row(file_sizes[i], "AVL дерево         ", avlt_size, 0, 0, 0);
            print_memory_row(file_sizes[i], "Хеш-таблица (откр.)", hash_open_size, 0, 1, hash_open.capacity);
            print_memory_row(file_sizes[i], "Хеш-таблица (цеп.) ", hash_chain_total, 0, 1, hash_chain.capacity);
            
            if (i < NUM_FILES - 1)
                printf("├────────────────┼─────────────────────┼────────────────────────────────────────────┤\n");
        }
        else
        {
            printf("│ %14zu │ Файл не найден                                     %20s │\n", file_sizes[i], "");
            if (i < NUM_FILES - 1)
                printf("├────────────────┼─────────────────────┼────────────────────────────────────────────┤\n");
        }
    }
    
    printf("└────────────────┴─────────────────────┴────────────────────────────────────────────┘\n");
    
    return exit_code;
}

static exit_t load_values_from_file(const char *filename, int **values, size_t *count)
{
    exit_t exit_code = OK;
    FILE *file = fopen(filename, "r");
    
    
    int temp;
    *count = 0;
    while (fscanf(file, "%d", &temp) == 1)
        (*count)++;
    
    rewind(file);
    
    if (*count == 0)
    {
        fclose(file);
        *values = NULL;
        return OK;
    }
    
    *values = malloc(*count * sizeof(int));
    if (!*values)
    {
        fclose(file);
        return ALLOC_ERR;
    }
    
    for (size_t i = 0; i < *count; i++)
    {
        if (fscanf(file, "%d", &(*values)[i]) != 1)
        {
            free(*values);
            fclose(file);
        }
    }
    
    fclose(file);
    return exit_code;
}

static exit_t load_values_to_structure(const char *filename, bst_t *bst, avlt_t *avlt,
                                       hash_open_t *hash_open, hash_chain_t *hash_chain,
                                       size_t (*hash_func)(int, size_t), hash_stats_t *stats_open,
                                       hash_stats_t *stats_chain)
{
    (void) hash_func;
    exit_t exit_code = OK;
    FILE *file = fopen(filename, "r");
    FILE *original_stdout = stdout;
    FILE *null_stream = fopen("/dev/null", "w");
    stdout = null_stream;

    int value;
    while (fscanf(file, "%d", &value) == 1 && exit_code == OK)
    {
        exit_code = insert_bst(bst, value);
        if (exit_code == OK)
            exit_code = insert_avlt(avlt, value);
        if (exit_code == OK)
            exit_code = insert_hash_open(hash_open, value, stats_open->func, stats_open, 1);
        (void) hash_chain;
        (void) stats_chain;
        if (exit_code == OK)
            exit_code = insert_hash_chain(hash_chain, value, stats_chain->func, stats_chain, 1);
    }
    
    fclose(file);
    stdout = original_stdout;
    fclose(null_stream);
    return exit_code;
}

static void print_performance_table_header(const char *title)
{
    printf("┌───────────────────────────────────────────────────────────────────────────────────┐\n");
    printf("│ %-101s │\n", title);
    printf("├────────────────┬─────────────────────┬────────────────────────────────────────────┤\n");
    printf("│  Кол-во эл-тов │   Структура         │ Ср. время (нс) / ср. сравн.                │\n");
    printf("├────────────────┼─────────────────────┼────────────────────────────────────────────┤\n");
}

static void print_performance_row(size_t size, const char *structure_name, 
                                 double time_ns, double cmp_count, int is_first)
{
    if (is_first)
    {
        if (cmp_count > 0)
            printf("│ %14zu │ %-16s │ %8.2lf / %8.3lf сравн.                 │\n", 
                   size, structure_name, time_ns, cmp_count);
        else
            printf("│ %14zu │ %-16s │ %20.2lf                │\n", 
                   size, structure_name, time_ns);
    }
    else
    {
        if (cmp_count > 0)
            printf("│ %14s │ %-16s │ %8.2lf / %8.3lf сравн.                 │\n", 
                   "", structure_name, time_ns, cmp_count);
        else
            printf("│ %14s │ %-16s │ %20.2lf                │\n", 
                   "", structure_name, time_ns);
    }
}

static void print_memory_table_header(void)
{
    printf("┌───────────────────────────────────────────────────────────────────────────────────┐\n");
    printf("│                       ИСПОЛЬЗОВАНИЕ ПАМЯТИ СТРУКТУРАМИ ДАННЫХ                     │\n");
    printf("├────────────────┬─────────────────────┬────────────────────────────────────────────┤\n");
    printf("│  Кол-во эл-тов │   Структура         │   Память (байт)                            │\n");
    printf("├────────────────┼─────────────────────┼────────────────────────────────────────────┤\n");
}

static void print_memory_row(size_t size, const char *structure_name, size_t bytes, int is_first, int is_hash, size_t cap)
{
    if (!is_hash)
    {
        if (is_first)
            printf("│ %14zu │ %-16s │ %20zu                       │\n", 
                   size, structure_name, bytes);
        else
            printf("│ %14s │ %-16s │ %20zu                       │\n", 
                   "", structure_name, bytes);
    }
    else
    {
        if (is_first)
            printf("│ %14zu │ %-16s │ %20zu емкость: %6zu       │\n", 
                   size, structure_name, bytes, cap);
        else
            printf("│ %14s │ %-16s │ %20zu емкость: %6zu       │\n", 
                   "", structure_name, bytes, cap);
    }
}
