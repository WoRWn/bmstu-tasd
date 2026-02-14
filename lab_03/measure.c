#define _POSIX_C_SOURCE 199309L
#include "change_mtx.h"
#include "change_vector.h"
#include "mtx.h"
#include "mult.h"
#include "sparse_mtx.h"
#include "sparse_vector.h"
#include "vector.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PERCENTAGES 5
#define SIZES 5
#define ITERS 10000
#define LESS_ITERS 1000
#define SIZE 100

static int measure_mult_vect_mtx(vect_t vector, mtx_t matrix, double *arr);
static int measure_mult_sparse_vect_mtx(sparse_vect_t vector, sparse_mtx_t matrix, double *arr);
static void calc_memory(vect_t vector, mtx_t matrix, sparse_vect_t sparse_vector, sparse_mtx_t sparse_matrix, size_t memory[][PERCENTAGES], size_t sparse_memory[][PERCENTAGES]);
static int calc_border_percentage(vect_t vector, mtx_t matrix, sparse_vect_t sparse_vector, sparse_mtx_t sparse_matrix, int *percentage);
static void fill_mtx_with_zeros(mtx_t *matrix, int zero_percentage);
static int fill_sparse_mtx_with_zeros(sparse_mtx_t *matrix, int zero_percentage);
static void fill_vector_with_zeros(vect_t *vector, int zero_percentage);
static int fill_sparse_vector_with_zeros(sparse_vect_t *vector, int zero_percentage);

size_t sizes[SIZES] = { 10, 50, 100, 200, 500 };
int percentages[PERCENTAGES] = { 0, 25, 50, 75, 100 };

int measure_mult(vect_t vector, mtx_t matrix, sparse_vect_t sparse_vector, sparse_mtx_t sparse_matrix)
{
    int exit_code = OK;
    double regular[PERCENTAGES];
    exit_code = measure_mult_vect_mtx(vector, matrix, regular);
    double sparse[PERCENTAGES];
    if (exit_code == OK)
        exit_code = measure_mult_sparse_vect_mtx(sparse_vector, sparse_matrix, sparse);
    size_t memory[SIZES][PERCENTAGES] = { 0 };
    size_t sparse_memory[SIZES][PERCENTAGES] = { 0 };
    if (exit_code == OK)
    {
        calc_memory(vector, matrix, sparse_vector, sparse_matrix, memory, sparse_memory);
        int border_percentage = 0;
        exit_code = calc_border_percentage(vector, matrix, sparse_vector, sparse_matrix, &border_percentage);
        if (exit_code == OK)
        {
            printf("Выбранный размер массивов: %d\n", SIZE);
            puts("");
            puts("Таблица зависимости времени умножения в секундах от способа хранения для разных процентов заполнености:");
            puts("");
            puts("Процент заполненности\tСтандартное хранение \tРазреженное хранение");
            for (size_t i = 0; i < PERCENTAGES; i++)
                printf("%20d%%\t%20.12lf\t%20.12lf\n", 100 - percentages[i], regular[i], sparse[i]);
            puts("");
            puts("Таблица зависимости времени умножения в процентах от способа хранения для разных процентов заполнености:");
            puts("");
            puts("Процент заполненности\tСтандартное хранение\tРазреженное хранение");
            for (size_t i = 0; i < PERCENTAGES; i++)
                printf("%20d%%\t%19.2lf%%\t%19.2lf%%\n", 100 - percentages[i], regular[i] / regular[0] * 100, sparse[i] / regular[0] * 100);
            puts("");
            printf("Процент заполненности с которого использование разреженного хранения становится неэффективным по времени: %d%%\n", 100 - border_percentage);
            puts("");
            puts("Таблица отношения объема занимаемой памяти для разреженного хранения к объему занимаемой памяти для \n"
                 "стандартного хранения в процентах для разных размеров и разных процентов заполненности:");
            puts("");
            printf("Размер\\Процент\t");
            for (size_t j = 0; j < PERCENTAGES; j++)
                printf("%8d%%\t", 100 - percentages[j]);
            puts("");
            for (size_t i = 0; i < SIZES; i++)
            {
                printf("%-14zu\t", sizes[i]);
                for (size_t j = 0; j < PERCENTAGES; j++)
                    printf("%8.2f%%\t", (double)sparse_memory[i][j] / memory[i][j] * 100);
                puts("");
            }
        }
    }
    return exit_code;
}

int measure_mult_vect_mtx(vect_t vector, mtx_t matrix, double *arr)
{
    int exit_code = OK;
    vector.size = SIZE;
    matrix.rows = SIZE;
    matrix.cols = SIZE;
    double time;
    size_t k = 0;
    for (size_t i = 0; i < PERCENTAGES; i++)
    {
        exit_code = alloc_vector(&vector);
        if (exit_code == OK)
            exit_code = alloc_mtx(&matrix);
        if (exit_code == OK)
        {
            fill_vector_with_zeros(&vector, percentages[i]);
            fill_mtx_with_zeros(&matrix, percentages[i]);
            double sum = 0.0;
            for (size_t j = 0; j < ITERS; j++)
            {
                vect_t result;
                struct timespec start, end;
                clock_gettime(CLOCK_MONOTONIC_RAW, &start);
                exit_code = mult_vect_mtx(vector, matrix, &result);
                clock_gettime(CLOCK_MONOTONIC_RAW, &end);
                if (exit_code == OK)
                {
                    time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
                    sum += time;
                }
            }
            if (exit_code == OK)
                arr[k++] = sum / ITERS;
        }
        free_vector(vector);
        free_mtx(matrix);
    }
    return exit_code;
}

int measure_mult_sparse_vect_mtx(sparse_vect_t vector, sparse_mtx_t matrix, double *arr)
{
    int exit_code = OK;
    vector.size = SIZE;
    matrix.rows = SIZE;
    matrix.cols = SIZE;
    double time;
    size_t k = 0;
    for (size_t i = 0; i < PERCENTAGES; i++)
    {
        matrix.nz_size = (SIZE * SIZE * (100 - percentages[i])) / 100;
        vector.nz_size = (SIZE * (100 - percentages[i])) / 100;
        exit_code = alloc_sparse_vector(&vector);
        if (exit_code == OK)
            exit_code = alloc_sparse_mtx(&matrix);
        if (exit_code == OK)
        {
            fill_sparse_vector_with_zeros(&vector, percentages[i]);
            fill_sparse_mtx_with_zeros(&matrix, percentages[i]);
            double sum = 0.0;
            for (size_t j = 0; j < ITERS; j++)
            {
                sparse_vect_t result;
                struct timespec start, end;
                clock_gettime(CLOCK_MONOTONIC_RAW, &start);
                exit_code = mult_sparse_vect_mtx(vector, matrix, &result);
                clock_gettime(CLOCK_MONOTONIC_RAW, &end);
                if (exit_code == OK)
                {
                    time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
                    sum += time;
                }
            }
            if (exit_code == OK)
                arr[k++] = sum / ITERS;
        }
        free_sparse_vector(vector);
        free_sparse_mtx(matrix);
    }
    return exit_code;
}

void calc_memory(vect_t vector, mtx_t matrix, sparse_vect_t sparse_vector, sparse_mtx_t sparse_matrix, size_t memory[][PERCENTAGES], size_t sparse_memory[][PERCENTAGES])
{
    for (size_t i = 0; i < SIZES; i++)
    {
        for (size_t j = 0; j < PERCENTAGES; j++)
        {
            sparse_matrix.nz_size = (sizes[i] * sizes[i] * (100 - percentages[j])) / 100;
            sparse_vector.nz_size = (sizes[i] * (100 - percentages[j])) / 100;
            vector.size = sizes[i];
            matrix.rows = sizes[i];
            matrix.cols = sizes[i];
            sparse_vector.size = sizes[i];
            sparse_matrix.rows = sizes[i];
            sparse_matrix.cols = sizes[i];

            memory[i][j] = vector.size * sizeof(int) + sizeof(size_t);
            memory[i][j] += matrix.rows * matrix.cols * sizeof(int) + matrix.rows * sizeof(int *);

            sparse_memory[i][j] = sparse_vector.nz_size * sizeof(int) * 2 + sizeof(size_t) * 2;
            sparse_memory[i][j] += sparse_matrix.nz_size * sizeof(int) * 2 + (sparse_matrix.cols + 1) * sizeof(int) + sizeof(size_t) * 3;
        }
    }
}

int calc_border_percentage(vect_t vector, mtx_t matrix, sparse_vect_t sparse_vector, sparse_mtx_t sparse_matrix, int *percentage)
{
    int exit_code = OK;
    vector.size = SIZE;
    matrix.rows = SIZE;
    matrix.cols = SIZE;
    sparse_vector.size = SIZE;
    sparse_matrix.rows = SIZE;
    sparse_matrix.cols = SIZE;

    double avg_regular = 0;
    double avg_sparse = 0;
    for (size_t i = 0; i < 100; i++)
    {
        sparse_matrix.nz_size = (SIZE * SIZE * (100 - i)) / 100;
        sparse_vector.nz_size = (SIZE * (100 - i)) / 100;

        exit_code = alloc_vector(&vector);
        if (exit_code == OK)
            exit_code = alloc_mtx(&matrix);
        if (exit_code == OK)
            exit_code = alloc_sparse_vector(&sparse_vector);
        if (exit_code == OK)
            exit_code = alloc_sparse_mtx(&sparse_matrix);
        if (exit_code == OK)
        {
            vect_t result1;
            sparse_vect_t result2;

            fill_vector_with_zeros(&vector, i);
            fill_mtx_with_zeros(&matrix, i);
            fill_sparse_vector_with_zeros(&sparse_vector, i);
            fill_sparse_mtx_with_zeros(&sparse_matrix, i);
            double sum_regular = 0.0;
            double sum_sparse = 0.0;
            double time;
            for (size_t j = 0; j < LESS_ITERS; j++)
            {

                struct timespec start, end;
                clock_gettime(CLOCK_MONOTONIC_RAW, &start);
                exit_code = mult_vect_mtx(vector, matrix, &result1);
                clock_gettime(CLOCK_MONOTONIC_RAW, &end);
                if (exit_code == OK)
                {
                    time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
                    sum_regular += time;
                }

                clock_gettime(CLOCK_MONOTONIC_RAW, &start);
                exit_code = mult_sparse_vect_mtx(sparse_vector, sparse_matrix, &result2);
                clock_gettime(CLOCK_MONOTONIC_RAW, &end);
                if (exit_code == OK)
                {
                    time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
                    sum_sparse += time;
                }
            }
            avg_regular = sum_regular / LESS_ITERS;
            avg_sparse = sum_sparse / LESS_ITERS;
            if (avg_regular < avg_sparse)
                *percentage = i;
            free_vector(result1);
            free_sparse_vector(result2);
        }
        free_vector(vector);
        free_mtx(matrix);
        free_sparse_vector(sparse_vector);
        free_sparse_mtx(sparse_matrix);
    }
    return exit_code;
}

void fill_mtx_with_zeros(mtx_t *matrix, int zero_percentage)
{
    size_t total_elements = matrix->rows * matrix->cols;
    size_t zero_count = (total_elements * zero_percentage) / 100;

    for (size_t i = 0; i < matrix->rows; i++)
        for (size_t j = 0; j < matrix->cols; j++)
            matrix->mtx[i][j] = (rand() % MTX_ELEM) + 1;

    for (size_t k = 0; k < zero_count; k++)
    {
        size_t i, j;
        do
        {
            i = rand() % matrix->rows;
            j = rand() % matrix->cols;
        } while (matrix->mtx[i][j] == 0);
        matrix->mtx[i][j] = 0;
    }
}

int fill_sparse_mtx_with_zeros(sparse_mtx_t *matrix, int zero_percentage)
{
    int exit_code = OK;
    mtx_t temp_mtx;
    temp_mtx.rows = matrix->rows;
    temp_mtx.cols = matrix->cols;

    exit_code = alloc_mtx(&temp_mtx);
    if (exit_code == OK)
    {
        fill_mtx_with_zeros(&temp_mtx, zero_percentage);
        regular_to_sparse_mtx(temp_mtx, matrix);
        free_mtx(temp_mtx);
    }
    return exit_code;
}

void fill_vector_with_zeros(vect_t *vector, int zero_percentage)
{
    size_t total_elements = vector->size;
    size_t zero_count = (total_elements * zero_percentage) / 100;

    for (size_t i = 0; i < total_elements; i++)
        vector->vect[i] = (rand() % VECT_ELEM) + 1;

    for (size_t k = 0; k < zero_count; k++)
    {
        size_t pos;
        do
        {
            pos = rand() % total_elements;
        } while (vector->vect[pos] == 0);
        vector->vect[pos] = 0;
    }
}

int fill_sparse_vector_with_zeros(sparse_vect_t *vector, int zero_percentage)
{
    int exit_code = OK;
    vect_t temp_vect;
    temp_vect.size = vector->size;

    exit_code = alloc_vector(&temp_vect);
    if (exit_code == OK)
    {
        fill_vector_with_zeros(&temp_vect, zero_percentage);
        regular_to_sparse_vector(temp_vect, vector);
        free_vector(temp_vect);
    }
    return exit_code;
}
