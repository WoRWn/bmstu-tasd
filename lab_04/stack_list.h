#ifndef STACK_LIST_H
#define STACK_LIST_H
#include "defines.h"
#include <stdio.h>

typedef struct list_elem_t
{
    struct list_elem_t *next;
    int value;
} list_elem_t;

typedef struct
{
    list_elem_t *ptr_stack;
    size_t size;
} stack_list_t;

exit_t process_stack_list(void);
exit_t fill_stack_list(stack_list_t *stack, size_t size);
exit_t free_stack_list(stack_list_t *stack);
exit_t sort_merged_stacks_list(stack_list_t stack1, stack_list_t stack2, stack_list_t *sorted_stack);

#endif
