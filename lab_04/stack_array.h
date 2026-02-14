#ifndef STACK_ARRAY_H
#define STACK_ARRAY_H
#include "defines.h"
#include <stdio.h>

typedef struct
{
    int stack_arr[MAX_LEN];
    int *ptr_stack;
    size_t size;
} stack_array_t;

exit_t process_stack_array(void);
exit_t fill_stack_array(stack_array_t *stack, size_t size);
exit_t free_stack_array(stack_array_t *stack);
exit_t sort_merged_stacks_array(stack_array_t stack1, stack_array_t stack2, stack_array_t *sorted_stack);

#endif
