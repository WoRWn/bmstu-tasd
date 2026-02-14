#define _POSIX_C_SOURCE 199309L
#include "defines.h"
#include "stack_array.h"
#include "stack_list.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ITERS 1000
#define SIZES 6

static void measure_sort_stacks_array(double *sum_time, int len);
static void measure_sort_stacks_list(double *sum_time, int len);
static void measure_push_array(double *sum_time, int len);
static void measure_push_list(double *sum_time, int len);
static void measure_pop_array(double *sum_time, int len);
static void measure_pop_list(double *sum_time, int len);

int lens[SIZES] = { 10, 50, 100, 250, 500, 1000 };

exit_t measure_sort_stacks(void)
{
    exit_t exit_code = OK;

    puts("\nТаблица времени добавления элементов:");
    puts("+--------+-------------------------------------------+-------------------------------------------+");
    puts("|        |          Абсолютные значения (нс)          |          Процентное соотношение (%)       |");
    puts("| Размер +---------------------+---------------------+---------------------+---------------------+");
    puts("|        | Стек в виде массива |  Стек в виде списка | Стек в виде массива |  Стек в виде списка |");
    puts("+--------+---------------------+---------------------+---------------------+---------------------+");

    for (size_t j = 0; j < SIZES; j++)
    {
        int len = lens[j];
        double sum_time_stack_array = 0.0;
        double sum_time_stack_list = 0.0;
        for (size_t i = 0; i < ITERS; i++)
        {
            measure_push_array(&sum_time_stack_array, len);
            measure_push_list(&sum_time_stack_list, len);
        }
        double time_stack_array = sum_time_stack_array / ITERS;
        double time_stack_list = sum_time_stack_list / ITERS;

        double time_percent_array = 100.0;
        double time_percent_list = (time_stack_list / time_stack_array) * 100;

        printf("| %6d | %19.6lf | %19.6lf | %18.2lf%% | %18.2lf%% |\n", len, time_stack_array, time_stack_list, time_percent_array, time_percent_list);
    }
    puts("+--------+---------------------+---------------------+---------------------+---------------------+");

    puts("\nТаблица времени удаления элементов:");
    puts("+--------+-------------------------------------------+-------------------------------------------+");
    puts("|        |          Абсолютные значения (нс)         |          Процентное соотношение (%)       |");
    puts("| Размер +---------------------+---------------------+---------------------+---------------------+");
    puts("|        | Стек в виде массива |  Стек в виде списка | Стек в виде массива |  Стек в виде списка |");
    puts("+--------+---------------------+---------------------+---------------------+---------------------+");

    for (size_t j = 0; j < SIZES; j++)
    {
        int len = lens[j];
        double sum_time_stack_array = 0.0;
        double sum_time_stack_list = 0.0;
        for (size_t i = 0; i < ITERS; i++)
        {
            measure_pop_array(&sum_time_stack_array, len);
            measure_pop_list(&sum_time_stack_list, len);
        }
        double time_stack_array = sum_time_stack_array / ITERS;
        double time_stack_list = sum_time_stack_list / ITERS;

        double time_percent_array = 100.0;
        double time_percent_list = (time_stack_list / time_stack_array) * 100;

        printf("| %6d | %19.6lf | %19.6lf | %18.2lf%% | %18.2lf%% |\n", len, time_stack_array, time_stack_list, time_percent_array, time_percent_list);
    }
    puts("+--------+---------------------+---------------------+---------------------+---------------------+");

    puts("\nТаблица времени сортировки:");
    puts("+--------+-------------------------------------------+-------------------------------------------+");
    puts("|        |          Абсолютные значения (нс)         |          Процентное соотношение (%)       |");
    puts("| Размер +---------------------+---------------------+---------------------+---------------------+");
    puts("|        | Стек в виде массива |  Стек в виде списка | Стек в виде массива |  Стек в виде списка |");
    puts("+--------+---------------------+---------------------+---------------------+---------------------+");

    for (size_t j = 0; j < SIZES - 1; j++)
    {
        int len = lens[j];
        double sum_time_stack_array = 0.0;
        double sum_time_stack_list = 0.0;
        for (size_t i = 0; i < ITERS; i++)
        {
            measure_sort_stacks_array(&sum_time_stack_array, len);
            measure_sort_stacks_list(&sum_time_stack_list, len);
        }
        double time_stack_array = sum_time_stack_array / ITERS;
        double time_stack_list = sum_time_stack_list / ITERS;

        double time_percent_array = 100.0;
        double time_percent_list = (time_stack_list / time_stack_array) * 100;

        printf("| %6d | %19.6lf | %19.6lf | %18.2lf%% | %18.2lf%% |\n", len, time_stack_array, time_stack_list, time_percent_array, time_percent_list);
    }
    puts("+--------+---------------------+---------------------+---------------------+---------------------+");

    puts("\nТаблица объема памяти:");
    puts("+--------+-------------------------------------------+-------------------------------------------+");
    puts("|        |          Абсолютные значения (байт)       |          Процентное соотношение (%)       |");
    puts("| Размер +---------------------+---------------------+---------------------+---------------------+");
    puts("|        | Стек в виде массива |  Стек в виде списка | Стек в виде массива |  Стек в виде списка |");
    puts("+--------+---------------------+---------------------+---------------------+---------------------+");

    for (size_t j = 0; j < SIZES; j++)
    {
        int len = lens[j];
        int memory_stack_array = 5 * sizeof(stack_array_t);
        int memory_stack_list = 5 * (sizeof(stack_list_t) + len * sizeof(list_elem_t));

        double memory_percent_array = 100.0;
        double memory_percent_list = ((double)memory_stack_list / memory_stack_array) * 100;

        printf("| %6d | %19d | %19d | %18.2lf%% | %18.2lf%% |\n", len * 5, memory_stack_array, memory_stack_list, memory_percent_array, memory_percent_list);
    }
    puts("+--------+---------------------+---------------------+---------------------+---------------------+");

    return exit_code;
}

static void measure_sort_stacks_array(double *sum_time, int len)
{
    stack_array_t stack_array;
    stack_array.size = 0;
    stack_array.ptr_stack = stack_array.stack_arr - 1;

    stack_array_t stack_array1;
    stack_array1.size = 0;
    stack_array1.ptr_stack = stack_array.stack_arr - 1;

    stack_array_t stack_array2;
    stack_array2.size = 0;
    int arr2[MAX_LEN];
    stack_array2.ptr_stack = arr2 - 1;

    fill_stack_array(&stack_array1, len);
    fill_stack_array(&stack_array2, len);

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC_RAW, &start);
    sort_merged_stacks_array(stack_array1, stack_array2, &stack_array);
    clock_gettime(CLOCK_MONOTONIC_RAW, &end);
    double time = (end.tv_sec - start.tv_sec) * 1e9 + end.tv_nsec - start.tv_nsec;
    *sum_time += time;

    free_stack_array(&stack_array1);
    free_stack_array(&stack_array2);
}

static void measure_sort_stacks_list(double *sum_time, int len)
{
    stack_list_t stack_list;
    stack_list.size = 0;
    stack_list.ptr_stack = NULL;

    stack_list_t stack_list1;
    stack_list1.size = 0;
    stack_list1.ptr_stack = NULL;

    stack_list_t stack_list2;
    stack_list2.size = 0;
    stack_list2.ptr_stack = NULL;

    fill_stack_list(&stack_list1, len);
    fill_stack_list(&stack_list2, len);

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC_RAW, &start);
    sort_merged_stacks_list(stack_list1, stack_list2, &stack_list);
    clock_gettime(CLOCK_MONOTONIC_RAW, &end);
    double time = (end.tv_sec - start.tv_sec) * 1e9 + end.tv_nsec - start.tv_nsec;
    *sum_time += time;
}

static void measure_push_array(double *sum_time, int len)
{
    stack_array_t stack_array;
    stack_array.size = 0;
    stack_array.ptr_stack = stack_array.stack_arr - 1;

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC_RAW, &start);
    fill_stack_array(&stack_array, len);
    clock_gettime(CLOCK_MONOTONIC_RAW, &end);
    double time = (end.tv_sec - start.tv_sec) * 1e9 + end.tv_nsec - start.tv_nsec;

    *sum_time += time;

    free_stack_array(&stack_array);
}

static void measure_push_list(double *sum_time, int len)
{
    stack_list_t stack_list;
    stack_list.size = 0;
    stack_list.ptr_stack = NULL;

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC_RAW, &start);
    fill_stack_list(&stack_list, len);
    clock_gettime(CLOCK_MONOTONIC_RAW, &end);
    double time = (end.tv_sec - start.tv_sec) * 1e9 + end.tv_nsec - start.tv_nsec;
    *sum_time += time;

    free_stack_list(&stack_list);
}

static void measure_pop_array(double *sum_time, int len)
{
    stack_array_t stack_array;
    stack_array.size = 0;
    stack_array.ptr_stack = stack_array.stack_arr - 1;

    fill_stack_array(&stack_array, len);

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC_RAW, &start);
    free_stack_array(&stack_array);
    clock_gettime(CLOCK_MONOTONIC_RAW, &end);
    double time = (end.tv_sec - start.tv_sec) * 1e9 + end.tv_nsec - start.tv_nsec;
    *sum_time += time;
}

static void measure_pop_list(double *sum_time, int len)
{
    stack_list_t stack_list;
    stack_list.size = 0;
    stack_list.ptr_stack = NULL;
    fill_stack_list(&stack_list, len);
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC_RAW, &start);
    free_stack_list(&stack_list);
    clock_gettime(CLOCK_MONOTONIC_RAW, &end);

    double time = (end.tv_sec - start.tv_sec) * 1e9 + end.tv_nsec - start.tv_nsec;
    *sum_time += time;
}
