#include "sparse_vector.h"
#include "arr.h"
#include "change_vector.h"
#include "defines.h"
#include "vector.h"
#include <stdio.h>
#include <stdlib.h>

static int input_sparse_vector_size(sparse_vect_t *vector);
static int fill_sparse_vector(sparse_vect_t *vector);
int fill_sparse_vector_by_coord(sparse_vect_t *vector);
static int fill_sparse_vector_auto(sparse_vect_t *vector);

int input_sparse_vector(sparse_vect_t *vector)
{
    int exit_code = OK;
    exit_code = input_sparse_vector_size(vector);
    if (exit_code == OK)
    {
        int method;
        puts("Выберите способ заполнения вектора:");
        puts("1 - Заполнение вручную стандартным способом.");
        puts("2 - Заполнение вручную ненулевых элементов координатным способом");
        puts("3 - Автоматическое заполнение.");
        if (scanf("%d", &method) != 1 || !(method > 0 && method < 4))
            exit_code = FILL_METHOD_ERR;
        else
        {
            if (method == 1)
                exit_code = fill_sparse_vector(vector);
            else if (method == 2)
                exit_code = fill_sparse_vector_by_coord(vector);
            else if (method == 3)
                exit_code = fill_sparse_vector_auto(vector);
        }
    }
    return exit_code;
}

int alloc_sparse_vector(sparse_vect_t *vector)
{
    int exit_code = OK;
    vector->values = calloc(vector->nz_size, sizeof(int));
    if (!vector->values)
        exit_code = VECTOR_ALLOC_ERR;
    vector->ind = calloc(vector->nz_size, sizeof(int));
    if (!vector->ind)
        exit_code = VECTOR_ALLOC_ERR;
    return exit_code;
}

void free_sparse_vector(sparse_vect_t vector)
{
    if (vector.values != NULL)
        free(vector.values);
    if (vector.ind != NULL)
        free(vector.ind);
}

void print_sparse_vector(sparse_vect_t vector)
{
    if (vector.nz_size != 0)
    {
        puts("Вектор значений:");
        print_arr(vector.values, vector.nz_size);
        puts("Вектор индексов строк соответствующих значений:");
        print_arr(vector.ind, vector.nz_size);
    }
    else
        puts("Вектор состоит только из нулевых значений.");
}

int input_sparse_vector_size(sparse_vect_t *vector)
{
    int exit_code = OK;
    puts("Введите размер вектора:");
    if (scanf("%zu", &vector->size) != 1 || !(vector->size > 0 && vector->size <= VECT_SIZE))
        exit_code = INVALID_VECTOR_SIZE;
    return exit_code;
}

int fill_sparse_vector(sparse_vect_t *vector)
{
    int exit_code = OK;
    vect_t temp_vector;
    temp_vector.size = vector->size;
    exit_code = alloc_vector(&temp_vector);
    if (exit_code == OK)
    {
        puts("Введите вектор:");
        for (size_t i = 0; i < temp_vector.size; i++)
            if (scanf("%d", &temp_vector.vect[i]) != 1)
                exit_code = INVALID_VECTOR_ELEM;
    }
    if (exit_code == OK)
        exit_code = regular_to_sparse_vector(temp_vector, vector);
    free_vector(temp_vector);
    return exit_code;
}

int fill_sparse_vector_by_coord(sparse_vect_t *vector)
{
    int exit_code = OK;
    vect_t temp_vector;
    temp_vector.size = vector->size;
    exit_code = alloc_vector(&temp_vector);
    if (exit_code == OK)
    {
        puts("Введите ненулевые элементы вектора координатным способом:");
        int is_running = 1;
        do
        {
            size_t i;
            printf("Введите индекс строки (от 0 до %zu):\n", temp_vector.size - 1);
            if (scanf("%zu", &i) != 1 || !(i <= temp_vector.size - 1))
                exit_code = INVALID_VECTOR_IND;
            else
            {
                puts("Введите элемент вектора:");
                if (scanf("%d", &temp_vector.vect[i]) != 1)
                    exit_code = INVALID_VECTOR_ELEM;
                else
                {
                    int choice;
                    puts("Элемент успешно записан.");
                    puts("Продолжить запись?");
                    puts("1 - Да.");
                    puts("2 - Нет.");
                    if (scanf("%d", &choice) != 1 || !(choice > 0 && choice < 3))
                        exit_code = INVALID_CHOICE;
                    else if (choice == 2)
                        is_running = 0;
                }
            }
        } while (is_running && exit_code == OK);
    }
    if (exit_code == OK)
        exit_code = regular_to_sparse_vector(temp_vector, vector);
    free_vector(temp_vector);
    return exit_code;
}

int fill_sparse_vector_auto(sparse_vect_t *vector)
{
    int exit_code = OK;
    vect_t temp_vector;
    temp_vector.size = vector->size;
    exit_code = alloc_vector(&temp_vector);
    if (exit_code == OK)
    {
        for (size_t i = 0; i < temp_vector.size; i++)
            temp_vector.vect[i] = rand() % VECT_ELEM;
    }
    if (exit_code == OK)
        exit_code = regular_to_sparse_vector(temp_vector, vector);
    if (exit_code == OK)
        puts("Вектор заполнился автоматически.");
    free_vector(temp_vector);
    return exit_code;
}