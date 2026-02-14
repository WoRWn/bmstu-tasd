#include "stack_list.h"
#include "menu.h"
#include <stdio.h>
#include <stdlib.h>

void *free_addresses[MAX_LEN];
size_t free_size;

static exit_t push_stack_list(stack_list_t *stack, int value);
static exit_t pop_stack_list(stack_list_t *stack, int *value);
static void print_stack_list(stack_list_t *stack);
static exit_t extend_stack_list(stack_list_t *stack);
static exit_t input_and_sort_merged_stacks(stack_list_t *stack);
static void sort_stack(stack_list_t *stack, stack_list_t *sorted_stack);

exit_t process_stack_list(void)
{
    exit_t exit_code = OK;
    stack_list_t stack;
    stack.size = 0;
    stack.ptr_stack = NULL;
    free_size = 0;

    int is_running = (exit_code == OK) ? 1 : 0;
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
                exit_code = push_stack_list(&stack, num);
            if (exit_code == OK)
                puts("Элемент добавлен в стек.");
            else
                puts("Переполнение стека.");
        }

        else if (command == 2)
            exit_code = extend_stack_list(&stack);
        else if (command == 3)
        {
            int value;
            exit_code = pop_stack_list(&stack, &value);
            if (exit_code == OK)
                printf("Элемент %d был удален из стека.\n", value);
            else
                puts("Ошибка удлаения: стек пуст.");
        }
        else if (command == 4)
            print_stack_list(&stack);
        else if (command == 5)
            exit_code = input_and_sort_merged_stacks(&stack);
    } while (is_running);
    if (stack.ptr_stack)
        free(stack.ptr_stack);
    return exit_code;
}

exit_t fill_stack_list(stack_list_t *stack, size_t size)
{
    exit_t exit_code = OK;
    for (size_t i = 0; i < size && exit_code == OK; i++)
        exit_code = push_stack_list(stack, i);
    return exit_code;
}

exit_t free_stack_list(stack_list_t *stack)
{
    exit_t exit_code = OK;
    int value;
    for (size_t i = stack->size; i-- > 0 && exit_code == OK;)
        exit_code = pop_stack_list(stack, &value);
    return exit_code;
}

exit_t sort_merged_stacks_list(stack_list_t stack1, stack_list_t stack2, stack_list_t *sorted_stack)
{
    exit_t exit_code = OK;
    if (stack1.size + stack2.size > MAX_LEN)
        exit_code = MERGED_STACK_OVERFLOW_ERR;
    else
    {
        stack_list_t merged_stack;
        merged_stack.size = 0;
        merged_stack.ptr_stack = NULL;

        int value;
        while (stack1.size > 0)
        {
            pop_stack_list(&stack1, &value);
            push_stack_list(&merged_stack, value);
        }

        while (stack2.size > 0)
        {
            pop_stack_list(&stack2, &value);
            push_stack_list(&merged_stack, value);
        }

        sort_stack(&merged_stack, sorted_stack);
    }
    return exit_code;
}

static exit_t push_stack_list(stack_list_t *stack, int value)
{
    exit_t exit_code = OK;
    if (stack->size + 1 > MAX_LEN)
        exit_code = STACK_OVERFLOW_ERR;
    else
    {
        list_elem_t *new_elem = malloc(sizeof(list_elem_t));
        if (!new_elem)
            exit_code = ALLOC_STACK_ERR;
        else
        {
            new_elem->value = value;
            new_elem->next = stack->ptr_stack;
            stack->ptr_stack = new_elem;
            stack->size++;
        }
    }
    return exit_code;
}

static exit_t pop_stack_list(stack_list_t *stack, int *value)
{
    exit_t exit_code = OK;
    if (stack->size == 0)
        exit_code = EMPTY_STACK_ERR;
    else
    {
        list_elem_t *cur_elem = stack->ptr_stack;
        *value = cur_elem->value;
        stack->ptr_stack = cur_elem->next;
        stack->size--;

        if (free_size < MAX_LEN)
            free_addresses[free_size++] = (void *)cur_elem;

        free(cur_elem);
    }
    return exit_code;
}

static void print_stack_list(stack_list_t *stack)
{
    if (stack->size == 0)
        puts("Стек пуст.");
    else
    {
        puts("Стек:");
        list_elem_t *cur_elem = stack->ptr_stack;
        while (cur_elem)
        {
            printf("Элемент: %d\tАдрес: %p\n", cur_elem->value, (void *)cur_elem);
            cur_elem = cur_elem->next;
        }
        puts("");
    }
    if (free_size == 0)
        puts("Список свободных областей пуст.");
    else
    {
        puts("Свободные области:");
        for (size_t i = free_size; i-- > 0;)
            printf("%p\n", free_addresses[i]);
        puts("");
    }
}

static exit_t extend_stack_list(stack_list_t *stack)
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
                push_stack_list(stack, num);
    }
    return exit_code;
}

static exit_t input_and_sort_merged_stacks(stack_list_t *stack)
{
    exit_t exit_code = OK;

    stack_list_t stack1;
    stack1.size = 0;
    stack1.ptr_stack = NULL;

    stack_list_t stack2;
    stack2.size = 0;
    stack2.ptr_stack = NULL;

    puts("Ввод первого стека.");
    exit_code = extend_stack_list(&stack1);

    if (exit_code == OK)
    {
        puts("Ввод второго стека.");
        exit_code = extend_stack_list(&stack2);
    }

    if (exit_code == OK)
    {
        exit_code = free_stack_list(stack);
        if (exit_code == OK)
            exit_code = sort_merged_stacks_list(stack1, stack2, stack);
        if (exit_code == OK)
            puts("Стек отсортирован.");
    }
    return exit_code;
}

static void sort_stack(stack_list_t *stack, stack_list_t *sorted_stack)
{
    stack_list_t temp_stack;
    temp_stack.size = 0;
    temp_stack.ptr_stack = NULL;

    for (size_t i = stack->size; i-- > 0;)
    {
        int value;
        pop_stack_list(stack, &value);

        int cur_elem = value;
        while (sorted_stack->size > 0 && cur_elem >= value)
        {
            pop_stack_list(sorted_stack, &cur_elem);
            if (cur_elem < value)
                push_stack_list(sorted_stack, cur_elem);
            else
                push_stack_list(&temp_stack, cur_elem);
        }

        push_stack_list(sorted_stack, value);

        while (temp_stack.size > 0)
        {
            int cur_elem;
            pop_stack_list(&temp_stack, &cur_elem);
            push_stack_list(sorted_stack, cur_elem);
        }
    }
}
