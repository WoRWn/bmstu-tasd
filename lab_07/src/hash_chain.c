#include "hash_chain.h"
#include "defines.h"
#include <stdlib.h>
#include "prime.h"
#include "hash_funcs.h"

exit_t init_hash_chain(hash_chain_t *table, hash_stats_t *stats)
{
    exit_t exit_code = OK;
    if (table)
    {
        table->capacity = MIN_TABLE_SIZE;
        hash_chain_slot_t *temp = calloc(table->capacity, sizeof(hash_chain_slot_t));
        if (!temp)
            exit_code = ALLOC_ERR;
        else
        {
            table->slots = temp;
            table->size = 0;
            stats->cmp_cnt = 0;
            stats->lim_collisions = LIM_COLLISIONS;
        }
    }
    return exit_code;
}

void free_hash_chain(hash_chain_t *table)
{
    for (size_t i = 0; i < table->capacity; i++)
    {
        node_t *current = table->slots[i].head;
        while (current)
        {
            node_t *temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(table->slots);
}

exit_t insert_hash_chain(hash_chain_t *table, int value, size_t (*hash_func)(int, size_t), hash_stats_t *stats, int allow_restruct)
{
    exit_t exit_code = OK;
    size_t found_pos;
    exit_t search_result = search_hash_chain(table, value, hash_func, &found_pos, stats);
    
    if (search_result == OK)
        return DUPLICATE_ERR;
    
    if (exit_code == OK && allow_restruct)
    {
        size_t occupied_slots = 0;
        for (size_t i = 0; i < table->capacity; i++)
            if (table->slots[i].head)
                occupied_slots++;

        if (occupied_slots >= LOAD_FACTOR * table->capacity)
        {
            size_t new_capacity = get_next_prime(table->capacity);
            exit_code = restruct_table_chain(table, stats, hash_func, new_capacity);
            if (exit_code == OK)
                printf("Перехеширование таблицы, емкость: %zu\n", table->capacity);
        }
    }

    if (exit_code == OK)
    {
        size_t pos = hash_func(value, table->capacity);
        node_t *cur = table->slots[pos].head;
        int chain_len = 0;

        while (cur)
        {
            if (cur->value == value)
                return DUPLICATE_ERR;
            chain_len++;
            cur = cur->next;
        }

        node_t *new_node = malloc(sizeof(node_t));
        if (!new_node)
            return ALLOC_ERR;

        new_node->value = value;
        new_node->next = NULL;

        if (!table->slots[pos].head)
        {
            table->slots[pos].head = new_node;
        }
        else
        {
            cur = table->slots[pos].head;
            while (cur->next)
                cur = cur->next;
            cur->next = new_node;
        }

        table->size++;

        if (allow_restruct && chain_len + 1 > stats->lim_collisions)
        {
            if (stats->func == hash_func_del)
                stats->func = hash_func_mul;
            else if (stats->func == hash_func_mul)
                stats->func = hash_func_del;

            exit_code = restruct_table_chain(table, stats, stats->func, table->capacity);
            if (exit_code == OK)
                puts("Хеш-таблица была реструктуризирована.");

            int max_chain_len = 0;
            for (size_t i = 0; i < table->capacity; i++)
            {
                chain_len = 0;
                node_t *cur = table->slots[i].head;
                while (cur)
                {
                    chain_len++;
                    cur = cur->next;
                }
                if (chain_len > max_chain_len)
                    max_chain_len = chain_len;
            }
            printf("%d\n", max_chain_len);
            if (max_chain_len > stats->lim_collisions)
            {
                size_t new_capacity = get_next_prime(table->capacity);
                exit_code = restruct_table_chain(table, stats, stats->func, new_capacity);
                if (exit_code == OK)
                    printf("Перехеширование таблицы, емкость: %zu\n", table->capacity);
            }
        }
    }
    return exit_code;
}


exit_t restruct_table_chain(hash_chain_t *table, hash_stats_t *stats, size_t (*hash_func)(int, size_t), size_t new_capacity)
{
    exit_t exit_code = OK;
    if (!hash_func)
        return 1;
    stats->cmp_cnt = stats->cmp_cnt;
    hash_chain_slot_t *old_slots = table->slots;
    size_t old_capacity = table->capacity;

    table->slots = NULL;
    table->capacity = new_capacity;
    table->size = 0;

    table->slots = calloc(new_capacity, sizeof(hash_chain_slot_t));
    if (!table->slots)
    {
        table->slots = old_slots;
        table->capacity = old_capacity;
        exit_code = ALLOC_ERR;
    }

    for (size_t i = 0; i < old_capacity && exit_code == OK; i++)
    {
        node_t *cur = old_slots[i].head;
        while (cur)
        {
            node_t *next = cur->next;
            size_t pos = hash_func(cur->value, table->capacity);
            cur->next = table->slots[pos].head;
            table->slots[pos].head = cur;
            table->size++;
            cur = next;
        }
    }

    free(old_slots);
    return exit_code;
}


exit_t delete_from_hash_chain(hash_chain_t *table, int value, size_t (*hash_func)(int, size_t), hash_stats_t *stats)
{
    exit_t exit_code = OK;
    if (table->size == 0)
        exit_code = EMPTY_TABLE_ERR;
    else
    {   
        stats->cmp_cnt = 0;
        size_t pos = hash_func(value, table->capacity);
        node_t **head_ptr = &table->slots[pos].head;
        node_t *current = *head_ptr;
        node_t *prev = NULL;
        
        while (current)
        {
            stats->cmp_cnt++;
            if (current->value == value)
            {
                if (prev)
                    prev->next = current->next;
                else
                    *head_ptr = current->next;
                
                free(current);
                if (table->slots[pos].head == NULL)
                    table->size--;
                return OK;
            }
            prev = current;
            current = current->next;
        }
        
        exit_code = VALUE_NOT_FOUND;
    }
    return exit_code;
}

exit_t search_hash_chain(hash_chain_t *table, int value, size_t (*hash_func)(int, size_t), size_t *found_pos, hash_stats_t *stats)
{
    exit_t exit_code = OK;
    if (table->size == 0)
        exit_code = EMPTY_TABLE_ERR;
    else
    {
        stats->cmp_cnt = 0;
        size_t pos = hash_func(value, table->capacity);
        node_t *current = table->slots[pos].head;
        
        while (current)
        {
            stats->cmp_cnt++;
            
            if (current->value == value)
            {
                if (found_pos)
                    *found_pos = pos;
                return OK;
            }
            current = current->next;
        }
        
        exit_code = VALUE_NOT_FOUND;
    }
    return exit_code;
}

void print_hash_chain(hash_chain_t table, hash_stats_t *stats)
{
    if (table.size == 0)
        puts("Пустая таблица.");
    else
    {
        (void) stats;
        for (size_t i = 0; i < table.capacity; i++)
        {
            printf("[%zu]: ", i);
            node_t *current = table.slots[i].head;
            
            if (!current)
                printf("∅");
            else
            {
                while (current)
                {
                    printf("%d", current->value);
                    if (current->next)
                        printf(" -> ");
                    current = current->next;
                }
            }
            printf("\n");
        }
    }
}

void clear_hash_chain(hash_chain_t *table)
{
    for (size_t i = 0; i < table->capacity; i++)
    {
        node_t *current = table->slots[i].head;
        while (current)
        {
            node_t *temp = current;
            current = current->next;
            free(temp);
        }
        table->slots[i].head = NULL;
    }
    table->size = 0;
}
