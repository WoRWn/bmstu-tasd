#include "defines.h"
#include "hash_open.h"
#include <stdlib.h>
#include <math.h>
#include "prime.h"
#include "hash_funcs.h"

exit_t init_hash_open(hash_open_t *table, hash_stats_t *stats)
{
    exit_t exit_code = OK;
    if (table)
    {
        table->capacity = MIN_TABLE_SIZE;
        hash_open_slot_t *temp = calloc(table->capacity, sizeof(hash_open_slot_t));
        if (!temp)
            exit_code = ALLOC_ERR;
        else
        {
            table->slots = temp;
            table->size = 0;
            stats->cmp_cnt = 0;
            int *temp_col = calloc(table->capacity, sizeof(int));
            if (!temp_col)  
            {
                exit_code = ALLOC_ERR;
                free(temp);
            }
            else
                stats->collisions = temp_col;
            stats->lim_collisions = LIM_COLLISIONS;
        }
    }
    return exit_code;
}

void free_hash_open(hash_open_t *table)
{
    free(table->slots);
}

exit_t insert_hash_open(hash_open_t *table, int value, size_t (*hash_func)(int, size_t), hash_stats_t *stats, int allow_restruct)
{
    exit_t exit_code = OK;
    size_t found_pos;
    exit_t search_result = search_hash_open(table, value, hash_func, &found_pos, stats);
    
    if (search_result == OK)
        return DUPLICATE_ERR;
        
    if (exit_code == OK && allow_restruct && table->size >= LOAD_FACTOR * table->capacity)
    {
        size_t new_capacity = get_next_prime(table->capacity);
        exit_code = restruct_table(table, stats, hash_func, new_capacity);
        if (exit_code == OK)
            printf("Перехеширование таблицы, емкость: %zu\n", table->capacity);
    }   

    if (exit_code == OK)
    {
        size_t pos = hash_func(value, table->capacity);
        size_t orig_pos = pos;
        size_t attempts = 0;

        while (table->slots[pos].status == OCCUPIED && exit_code == OK)
        {
            if (table->slots[pos].value == value)
                exit_code = DUPLICATE_ERR;
            if (exit_code == OK)
            {
                attempts++;
                pos = (orig_pos + attempts) % table->capacity;  
            }
                       
        }
        if (exit_code == OK)
        {   
            stats->collisions[pos] = attempts;
            table->slots[pos].value = value;
            table->slots[pos].status = OCCUPIED;
            table->size++;

            int cur_col = stats->collisions[pos];
            if (allow_restruct && cur_col > stats->lim_collisions)
            {
                if (stats->func == hash_func_del)
                    stats->func = hash_func_mul;
                else if (stats->func == hash_func_mul)
                    stats->func = hash_func_del;
                else
                    stats->func = hash_func_del;
                exit_code = restruct_table(table, stats, stats->func, table->capacity);
                if (exit_code == OK)
                    puts("Хеш-таблица была реструктуризирована.");
                
                // int max_col = 0;
                // for (size_t i = 0; i < table->capacity; i++)
                //     if (stats->collisions[i] > max_col)
                //         max_col = stats->collisions[i];
                
                // if (max_col > stats->lim_collisions)
                // {
                //     size_t new_capacity = get_next_prime(table->capacity);
                //     exit_code = restruct_table(table, stats, stats->func, new_capacity);
                //     if (exit_code == OK)
                //         printf("Перехеширование таблицы, емкость: %zu\n", table->capacity);
                // }
            }   
        }   
    }
    return exit_code;
}

exit_t restruct_table(hash_open_t *table, hash_stats_t *stats, size_t (*hash_func)(int, size_t), size_t new_capacity)
{
    exit_t exit_code = OK;
    hash_open_slot_t *old_slots = table->slots;
    int *old_collisions = stats->collisions;
    size_t old_capacity = table->capacity;

    table->slots = NULL;
    stats->collisions = NULL;
    table->capacity = new_capacity;
    table->size = 0;

    table->slots = calloc(new_capacity, sizeof(hash_open_slot_t));
    stats->collisions = calloc(new_capacity, sizeof(int));

    if (!table->slots || !stats->collisions)
    {
        free(table->slots);
        free(stats->collisions);

        table->slots = old_slots;
        stats->collisions = old_collisions;
        table->capacity = old_capacity;

        exit_code = ALLOC_ERR;
    }

    for (size_t i = 0; i < old_capacity && exit_code == OK; i++)
        if (old_slots[i].status == OCCUPIED)
            exit_code = insert_hash_open(table, old_slots[i].value, hash_func, stats, 0);

    free(old_slots);
    free(old_collisions);

    return exit_code;
}

exit_t delete_from_hash_open(hash_open_t *table, int value, size_t (*hash_func)(int, size_t), hash_stats_t *stats)
{
    exit_t exit_code = OK;
    if (table->size == 0)
        exit_code =  EMPTY_TABLE_ERR;
    else
    {   
        stats->cmp_cnt = 0;
        size_t pos = hash_func(value, table->capacity);
        size_t orig_pos = pos;
        size_t attempts = 0;
        int is_found = 0;
        while (attempts < table->capacity && exit_code == OK && !is_found)
        {
            stats->cmp_cnt++;

            if (table->slots[pos].status == EMPTY)
                exit_code = VALUE_NOT_FOUND;
            else if (table->slots[pos].status == OCCUPIED && table->slots[pos].value == value)
            {
                table->slots[pos].status = DELETED;
                stats->collisions[pos] = 0;
                table->size--;
                is_found = 1;
            }
            else
            {
                attempts++;
                pos = (orig_pos + attempts) % table->capacity;
            }
        }
        if (!is_found)
            exit_code = VALUE_NOT_FOUND;
    }
    return exit_code;
}

exit_t search_hash_open(hash_open_t *table, int value, size_t (*hash_func)(int, size_t), size_t *found_pos, hash_stats_t *stats)
{
    exit_t exit_code = OK;
    if (table->size == 0)
        exit_code = EMPTY_TABLE_ERR;
    else
    {
        stats->cmp_cnt = 0;
        size_t pos = hash_func(value, table->capacity);
        size_t orig_pos = pos;
        size_t attempts = 0;
        int is_found = 0;
        while (attempts < table->capacity && exit_code == OK && !is_found)
        {
            stats->cmp_cnt++;
            
            if (table->slots[pos].status == EMPTY)
                exit_code = VALUE_NOT_FOUND;
            else if (table->slots[pos].status == OCCUPIED && 
                     table->slots[pos].value == value)
            {
                is_found = 1;
                if (found_pos)
                    *found_pos = pos;
            }
            else
            {
                attempts++;
                pos = (orig_pos + attempts) % table->capacity;
            }
        }
        
        if (!is_found && exit_code == OK)
            exit_code = VALUE_NOT_FOUND;
    }
    return exit_code;
}

void print_hash_open(hash_open_t table, hash_stats_t *stats)
{
    if (table.size == 0)
        puts("Пустая таблица.");
    else
    {
        for (size_t i = 0; i < table.capacity; i++)
        {
            printf("[%zu]: ", i);
            if (table.slots[i].status == OCCUPIED)
                printf("%d", table.slots[i].value);
            else if (table.slots[i].status == EMPTY)
                printf("∅");
            else if (table.slots[i].status == DELETED)
                printf("del");
            printf(" коллизии: %d\n", stats->collisions[i]);
        }
    }
}

void clear_hash_open(hash_open_t *table)
{
    for (size_t i = 0; i < table->capacity; i++)
        table->slots[i].status = EMPTY;
    table->size = 0;
}
