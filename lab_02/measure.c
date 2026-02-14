#define _POSIX_C_SOURCE 199309L
#include "measure.h"
#include "defines.h"
#include "table_op.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ITERS 1000

void measure_sort_table(void (*sort_table)(record_t *, size_t), record_t *table, size_t records_cnt, double *avg_time)
{
    double time;
    double time_sum = 0;
    for (size_t i = 0; i < ITERS; i++)
    {
        record_t *temp_table = calloc(records_cnt, sizeof(record_t));
        for (size_t i = 0; i < records_cnt; i++)
            temp_table[i] = table[i];

        struct timespec start, end;
        clock_gettime(CLOCK_MONOTONIC_RAW, &start);
        sort_table(temp_table, records_cnt);
        clock_gettime(CLOCK_MONOTONIC_RAW, &end);

        time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
        time_sum += time;

        free(temp_table);
    }
    *avg_time = time_sum / ITERS;
}

void measure_key_table(void (*sort_table)(key_record_t *, size_t), key_record_t *table, size_t records_cnt, double *avg_time)
{
    double time;
    double time_sum = 0;

    for (size_t i = 0; i < ITERS; i++)
    {
        key_record_t *temp_table = calloc(records_cnt, sizeof(key_record_t));
        for (size_t i = 0; i < records_cnt; i++)
            temp_table[i] = table[i];

        struct timespec start, end;
        clock_gettime(CLOCK_MONOTONIC_RAW, &start);
        sort_table(temp_table, records_cnt);
        clock_gettime(CLOCK_MONOTONIC_RAW, &end);

        time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
        time_sum += time;

        free(temp_table);
    }
    *avg_time = time_sum / ITERS;
}
