#ifndef DEFINES_H
#define DEFINES_H
#include <stdio.h>

#define QUEUE_LEN 1000
#define FREE_ADDRESSES_LIM 1000

typedef enum exit_t
{
    OK,
    QUEUE_OVERFLOW,
    EMPTY_QUEUE,
    INVALID_MENU_COMMAND,
    INVALID_QUEUE_MENU_COMMAND,
    INVALID_SIMULATION_MENU_COMMAND,
    INVALID_QUEUE_ELEM,
    QUEUE_ALLOC_ERR,
    NULL_FREE_PTR_ERR
} exit_t;

typedef struct elem_t
{
    double time;
    int value;
    int count;
} elem_t;

typedef struct
{
    int cur_queue_size;
    int avg_queue_size;

    double cur_time;
    int input_cnt;
    int output_cnt;
    int service_device_activations;
    double service_device_free_time;
} stats_t;

typedef struct
{
    double t1_start;
    double t1_end;
    double t2_start;
    double t2_end;
    int count;
} sim_settings_t;

#endif
