#include "vector.h"
#include "arr.h"
#include "defines.h"
#include <stdio.h>
#include <stdlib.h>

static int input_vector_size(vect_t *vector);
static int fill_vector(vect_t *vector);
static int fill_vector_by_coord(vect_t *vector);
static void fill_vector_auto(vect_t *vector);

int input_vector(vect_t *vector)
{
    int exit_code = OK;
    exit_code = input_vector_size(vector);
    if (exit_code == OK)
    {
        exit_code = alloc_vector(vector);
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
                    exit_code = fill_vector(vector);
                else if (method == 2)
                    exit_code = fill_vector_by_coord(vector);
                else if (method == 3)
                    fill_vector_auto(vector);
            }
        }
    }
    return exit_code;
}

int alloc_vector(vect_t *vector)
{
    int exit_code = OK;
    vector->vect = calloc(vector->size, sizeof(int));
    if (!vector->vect)
        exit_code = VECTOR_ALLOC_ERR;
    return exit_code;
}

void free_vector(vect_t vector)
{
    if (vector.vect != NULL)
        free(vector.vect);
}

void print_vector(vect_t vector)
{
    puts("Вектор:");
    print_arr(vector.vect, vector.size);
}

int input_vector_size(vect_t *vector)
{
    int exit_code = OK;
    puts("Введите размер вектора:");
    if (scanf("%zu", &vector->size) != 1 || !(vector->size > 0 && vector->size <= VECT_SIZE))
        exit_code = INVALID_VECTOR_SIZE;
    return exit_code;
}

int fill_vector(vect_t *vector)
{
    int exit_code = OK;
    puts("Введите вектор:");
    for (size_t i = 0; i < vector->size; i++)
        if (scanf("%d", &vector->vect[i]) != 1)
            exit_code = INVALID_VECTOR_ELEM;
    return exit_code;
}

int fill_vector_by_coord(vect_t *vector)
{
    int exit_code = OK;
    puts("Введите ненулевые элементы вектора координатным способом:");
    int is_running = 1;
    do
    {
        size_t i;
        printf("Введите индекс строки (от 0 до %zu):\n", vector->size - 1);
        if (scanf("%zu", &i) != 1 || !(i <= vector->size - 1))
            exit_code = INVALID_VECTOR_IND;
        else
        {
            puts("Введите элемент вектора:");
            if (scanf("%d", &vector->vect[i]) != 1)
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
    return exit_code;
}

void fill_vector_auto(vect_t *vector)
{
    for (size_t i = 0; i < vector->size; i++)
        vector->vect[i] = 1; // rand() % VECT_ELEM;
    puts("Вектор заполнился автоматически.");
}
