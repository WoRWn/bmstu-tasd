#include "stack_array.h"
#include "menu.h"
#include <stdio.h>
#include <stdlib.h>

static exit_t push_stack_array(stack_array_t *stack, int value);
static exit_t pop_stack_array(stack_array_t *stack, int *value);
static void print_stack_array(stack_array_t *stack);
static exit_t extend_stack_array(stack_array_t *stack);
static exit_t input_and_sort_merged_stacks(stack_array_t *stack);
static void sort_stack(stack_array_t *stack, stack_array_t *sorted_stack);

exit_t process_stack_array(void)
{
    exit_t exit_code = OK;
    stack_array_t stack;
    stack.size = 0;
    stack.ptr_stack = stack.stack_arr - 1;

    int is_running = 1;
    do
    {
        int command;
        print_stack_menu();
        if (scanf("%d", &command) != 1 || command < 0 || command > 5)
        {
            if (exit_code == OK)
            {
                is_running = 0;
                exit_code = INVALID_STACK_MENU_COMMAND;
            }
            else
            {
                int c;
                while ((c = getchar()) != '\n' && c != EOF)
                {
                }
            }
        }
        else if (command == 0)
            is_running = 0;
        else if (command == 1)
        {
            int num;
            puts("Введите элемент для добавления в стек:");
            if (scanf("%d", &num) != 1)
                exit_code = INVALID_ELEM;
            else
                exit_code = push_stack_array(&stack, num);
            if (exit_code == OK)
                puts("Элемент добавлен в стек.");
            else
                puts("Переполнение стека.");
        }
        else if (command == 2)
            exit_code = extend_stack_array(&stack);
        else if (command == 3)
        {
            int value;
            exit_code = pop_stack_array(&stack, &value);
            if (exit_code == OK)
                printf("Элемент %d был удален из стека.\n", value);
            else
                puts("Ошибка удаления: стек пуст.");
        }
        else if (command == 4)
            print_stack_array(&stack);
        else if (command == 5)
            exit_code = input_and_sort_merged_stacks(&stack);
    } while (is_running);
    return exit_code;
}

exit_t fill_stack_array(stack_array_t *stack, size_t size)
{
    exit_t exit_code = OK;
    for (size_t i = 0; i < size && exit_code == OK; i++)
        exit_code = push_stack_array(stack, i);
    return exit_code;
}

exit_t free_stack_array(stack_array_t *stack)
{
    exit_t exit_code = OK;
    int value;
    for (size_t i = stack->size; i-- > 0 && exit_code == OK;)
        exit_code = pop_stack_array(stack, &value);
    return exit_code;
}

exit_t sort_merged_stacks_array(stack_array_t stack1, stack_array_t stack2, stack_array_t *sorted_stack)
{
    exit_t exit_code = OK;
    if (stack1.size + stack2.size > MAX_LEN)
        exit_code = MERGED_STACK_OVERFLOW_ERR;
    else
    {
        stack_array_t merged_stack;
        int arr[MAX_LEN];
        merged_stack.ptr_stack = arr - 1;
        merged_stack.size = 0;

        int value;
        while (stack1.size > 0)
        {
            pop_stack_array(&stack1, &value);
            push_stack_array(&merged_stack, value);
        }

        while (stack2.size > 0)
        {
            pop_stack_array(&stack2, &value);
            push_stack_array(&merged_stack, value);
        }

        sort_stack(&merged_stack, sorted_stack);
    }
    return exit_code;
}

static exit_t push_stack_array(stack_array_t *stack, int value)
{
    exit_t exit_code = OK;
    if (stack->size + 1 > MAX_LEN)
        exit_code = STACK_OVERFLOW_ERR;
    else
    {
        stack->ptr_stack++;
        *(stack->ptr_stack) = value;
        stack->size++;
    }
    return exit_code;
}

static exit_t pop_stack_array(stack_array_t *stack, int *value)
{
    exit_t exit_code = OK;
    if (stack->size == 0)
        exit_code = EMPTY_STACK_ERR;
    else
    {
        *value = *(stack->ptr_stack);
        stack->ptr_stack--;
        stack->size--;
    }
    return exit_code;
}

static void print_stack_array(stack_array_t *stack)
{
    if (stack->size == 0)
        puts("Стек пуст.");
    else
    {
        puts("Стек:");
        int *cur_elem = stack->ptr_stack;
        for (size_t i = 0; i < stack->size; i++)
        {
            printf("%d ", *cur_elem);
            cur_elem--;
        }
        puts("");
    }
}

static exit_t extend_stack_array(stack_array_t *stack)
{
    exit_t exit_code = OK;
    puts("Введите кол-во элементов для добавления в стек:");
    int cnt;
    if (scanf("%d", &cnt) != 1 || cnt <= 0)
        exit_code = INVALID_ELEMS_CNT;
    else if (stack->size + cnt > MAX_LEN)
        exit_code = STACK_OVERFLOW_ERR;
    else
    {
        printf("Введите %d элементов для добавления в стек:\n", cnt);
        int num;
        for (size_t i = 0; i < (size_t)cnt; i++)
            if (scanf("%d", &num) != 1)
                exit_code = INVALID_ELEM;
            else
                push_stack_array(stack, num);
    }
    return exit_code;
}

static exit_t input_and_sort_merged_stacks(stack_array_t *stack)
{
    exit_t exit_code = OK;

    stack_array_t stack1;
    stack1.size = 0;
    int arr1[MAX_LEN];
    stack1.ptr_stack = arr1 - 1;

    stack_array_t stack2;
    stack2.size = 0;
    int arr2[MAX_LEN];
    stack2.ptr_stack = arr2 - 1;

    puts("Ввод первого стека.");
    exit_code = extend_stack_array(&stack1);

    if (exit_code == OK)
    {
        puts("Ввод второго стека.");
        exit_code = extend_stack_array(&stack2);
    }

    if (exit_code == OK)
    {
        exit_code = free_stack_array(stack);
        if (exit_code == OK)
            exit_code = sort_merged_stacks_array(stack1, stack2, stack);
        if (exit_code == OK)
            puts("Стек отсортирован.");
    }
    return exit_code;
}

static void sort_stack(stack_array_t *stack, stack_array_t *sorted_stack)
{
    stack_array_t temp_stack;
    int arr[MAX_LEN];
    temp_stack.size = 0;
    temp_stack.ptr_stack = arr - 1;

    for (size_t i = stack->size; i-- > 0;)
    {
        int value;
        pop_stack_array(stack, &value);

        int cur_elem = value;
        while (sorted_stack->size > 0 && cur_elem >= value)
        {
            pop_stack_array(sorted_stack, &cur_elem);
            if (cur_elem < value)
                push_stack_array(sorted_stack, cur_elem);
            else
                push_stack_array(&temp_stack, cur_elem);
        }

        push_stack_array(sorted_stack, value);

        while (temp_stack.size > 0)
        {
            int cur_elem;
            pop_stack_array(&temp_stack, &cur_elem);
            push_stack_array(sorted_stack, cur_elem);
        }
    }
}
