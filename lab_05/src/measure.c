#define _POSIX_C_SOURCE 199309L
#include "queue_array.h"
#include "queue_list.h"
#include "simulation.h"
#include <stdlib.h>
#include <time.h>

#define VALUE_LIM 100
#define ITERS 1000
#define SIZES 8

#define QUEUE_ARRAY 0
#define QUEUE_LIST 1

size_t test_sizes = SIZES;
size_t sizes[SIZES] = { 10, 25, 50, 100, 250, 500, 650, 1000 };

stats_t stats1 = { 0, 0, 0.0, 0, 0, 0, 0.0 };
sim_settings_t settings1 = { 0, 6, 0, 1, 5 };

static exit_t measure_fill_queues(size_t size, double *time_array, double *time_list);
static exit_t measure_clear_queues(size_t size, double *time_array, double *time_list);
static exit_t measure_simulation_time(double *time_array, double *time_list, int size);

exit_t measure_queues_operations(void)
{
    exit_t exit_code = OK;

    double time_array;
    double time_list;

    puts("");
    puts("Результаты измерения времени заполнения очередей:");
    puts("+--------+------------------------------------------------+------------------------------------------------+");
    puts("|        |            Абсолютные значения (нс)            |             Процентное соотношение (%)         |");
    puts("| Размер +------------------------+-----------------------+------------------------+-----------------------+");
    puts("|        | Очередь в виде массива | Очередь в виде списка | Очередь в виде массива | Очередь в виде списка |");
    puts("+--------+------------------------+-----------------------+------------------------+-----------------------+");

    for (size_t i = 0; i < test_sizes; i++)
    {
        measure_fill_queues(sizes[i], &time_array, &time_list);
        double time_percent_array = 100.0;
        double time_percent_list = (time_list / time_array) * 100;
        printf("| %6zu | %22.6lf | %21.6lf | %21.2lf%% | %20.2lf%% |\n", sizes[i], time_array, time_list, time_percent_array, time_percent_list);
    }
    puts("+--------+-----------------------+-----------------------+-----------------------+-----------------------+");

    puts("");
    puts("Результаты измерения времени очистки очередей:");
    puts("+--------+------------------------------------------------+------------------------------------------------+");
    puts("|        |            Абсолютные значения (нс)            |              Процентное соотношение (%)        |");
    puts("| Размер +------------------------+-----------------------+------------------------+-----------------------+");
    puts("|        | Очередь в виде массива | Очередь в виде списка | Очередь в виде массива | Очередь в виде списка |");
    puts("+--------+------------------------+-----------------------+------------------------+-----------------------+");

    for (size_t i = 0; i < test_sizes; i++)
    {
        measure_clear_queues(sizes[i], &time_array, &time_list);
        double time_percent_array = 100.0;
        double time_percent_list = (time_list / time_array) * 100;
        printf("| %6zu | %22.6lf | %21.6lf | %21.2lf%% | %20.2lf%% |\n", sizes[i], time_array, time_list, time_percent_array, time_percent_list);
    }
    puts("+--------+-----------------------+-----------------------+-----------------------+-----------------------+");

    size_t size_array;
    size_t size_list;
    puts("");
    puts("Размеры очередей в байтах:");
    puts("+--------+------------------------------------------------+------------------------------------------------+");
    puts("|        |             Абсолютные значения (байт)         |             Процентное соотношение (%)         |");
    puts("| Размер +------------------------+-----------------------+------------------------+-----------------------+");
    puts("|        | Очередь в виде массива | Очередь в виде списка | Очередь в виде массива | Очередь в виде списка |");
    puts("+--------+------------------------+-----------------------+------------------------+-----------------------+");

    for (size_t i = 0; i < test_sizes; i++)
    {
        size_array = sizeof(queue_arr_t);
        size_list = sizeof(queue_list_t) + sizeof(node_t) * sizes[i];
        double memory_percent_array = 100.0;
        double memory_percent_list = ((double)size_list / size_array) * 100;
        printf("| %6zu | %22zu | %21zu | %21.2lf%% | %20.2lf%% |\n", sizes[i], size_array, size_list, memory_percent_array, memory_percent_list);
    }
    puts("+--------+------------------------------------------------+------------------------------------------------+");

    return exit_code;
}

static exit_t measure_fill_queues(size_t size, double *time_array, double *time_list)
{
    exit_t exit_code = OK;

    queue_arr_t queue_arr;
    init_queue_array(&queue_arr);
    queue_arr.max_size = size;

    queue_list_t queue_list;
    init_queue_list(&queue_list);
    queue_list.max_size = size;

    double time_sum_array = 0.0;
    double time_sum_list = 0.0;
    struct timespec start, end;

    for (size_t i = 0; i < ITERS; i++)
    {
        clock_gettime(CLOCK_MONOTONIC_RAW, &start);
        fill_queue_array(&queue_arr);
        clock_gettime(CLOCK_MONOTONIC_RAW, &end);

        clear_queue_array(&queue_arr);
        time_sum_array += (end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec);
    }

    for (size_t i = 0; i < ITERS; i++)
    {
        clock_gettime(CLOCK_MONOTONIC_RAW, &start);
        fill_queue_list(&queue_list);
        clock_gettime(CLOCK_MONOTONIC_RAW, &end);

        clear_queue_list(&queue_list);
        time_sum_list += (end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec);
    }

    *time_array = time_sum_array / ITERS;
    *time_list = time_sum_list / ITERS;
    return exit_code;
}

static exit_t measure_clear_queues(size_t size, double *time_array, double *time_list)
{
    exit_t exit_code = OK;

    queue_arr_t queue_arr;
    init_queue_array(&queue_arr);
    queue_arr.max_size = size;

    queue_list_t queue_list;
    init_queue_list(&queue_list);
    queue_list.max_size = size;

    double time_sum_array = 0.0;
    double time_sum_list = 0.0;
    struct timespec start, end;

    for (size_t i = 0; i < ITERS; i++)
    {
        fill_queue_array(&queue_arr);

        clock_gettime(CLOCK_MONOTONIC_RAW, &start);
        clear_queue_array(&queue_arr);
        clock_gettime(CLOCK_MONOTONIC_RAW, &end);

        time_sum_array += (end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec);
    }

    for (size_t i = 0; i < ITERS; i++)
    {
        fill_queue_list(&queue_list);

        clock_gettime(CLOCK_MONOTONIC_RAW, &start);
        clear_queue_list(&queue_list);
        clock_gettime(CLOCK_MONOTONIC_RAW, &end);

        time_sum_list += (end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec);
    }

    *time_array = time_sum_array / ITERS;
    *time_list = time_sum_list / ITERS;
    return exit_code;
}

static exit_t measure_simulation_time(double *time_array, double *time_list, int size)
{
    exit_t exit_code = OK;

    double time_sum_array = 0.0;
    double time_sum_list = 0.0;
    struct timespec start, end;

    settings1.t1_start = 0.0;
    settings1.t1_end = 5.0;
    settings1.t2_start = 0.0;
    settings1.t2_end = 4.0;
    settings1.count = 1;

    FILE *original_stdout = stdout;
    FILE *null_output = fopen("/dev/null", "w");

    if (!null_output)
        null_output = stdout;

    stdout = null_output;

    for (size_t i = 0; i < ITERS; i++)
    {
        clock_gettime(CLOCK_MONOTONIC_RAW, &start);
        simulate_array(size);
        clock_gettime(CLOCK_MONOTONIC_RAW, &end);
        time_sum_array += (end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec);

        clock_gettime(CLOCK_MONOTONIC_RAW, &start);
        simulate_list(size);
        clock_gettime(CLOCK_MONOTONIC_RAW, &end);
        time_sum_list += (end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec);
    }

    stdout = original_stdout;

    if (null_output != stdout)
        fclose(null_output);

    *time_array = time_sum_array / ITERS;
    *time_list = time_sum_list / ITERS;

    return exit_code;
}

exit_t measure_simulation_performance(void)
{
    exit_t exit_code = OK;

    double time_array;
    double time_list;

    puts("");
    puts("Сравнение времени моделирования обслуживания очереди:");
    puts("+--------+------------------------------------------------+------------------------------------------------+");
    puts("| Лимит  |             Абсолютные значения (с)            |             Процентное соотношение (%)         |");
    puts("| обслуж +------------------------+-----------------------+------------------------+-----------------------+");
    puts("| заявок | Очередь в виде массива | Очередь в виде списка | Очередь в виде массива | Очередь в виде списка |");
    puts("+--------+------------------------+-----------------------+------------------------+-----------------------+");

    for (size_t i = 0; i < test_sizes; i++)
    {
        measure_simulation_time(&time_array, &time_list, sizes[i]);
        double time_percent_array = 100.0;
        double time_percent_list = (time_list / time_array) * 100;
        printf("| %6zu | %22.6lf | %21.6lf | %21.2lf%% | %20.2lf%% |\n", sizes[i], time_array, time_list, time_percent_array, time_percent_list);
    }
    puts("+--------+-----------------------+-----------------------+-----------------------+-----------------------+");

    return exit_code;
}
