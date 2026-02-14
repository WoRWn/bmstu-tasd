#include "mtx.h"
#include "arr.h"
#include "defines.h"
#include <stdio.h>
#include <stdlib.h>

static int fill_mtx(mtx_t *matrix);
static int fill_mtx_by_coords(mtx_t *matrix);
static void fill_mtx_auto(mtx_t *matrix);

int input_mtx(mtx_t *matrix)
{
    int exit_code = OK;

    exit_code = alloc_mtx(matrix);
    if (exit_code == OK)
    {
        int method;
        puts("Выберите способ заполнения матрицы:");
        puts("1 - Заполнение вручную стандартным способом.");
        puts("2 - Заполнение вручную ненулевых элементов координатным способом");
        puts("3 - Автоматическое заполнение.");
        if (scanf("%d", &method) != 1 || !(method > 0 && method < 4))
            exit_code = FILL_METHOD_ERR;
        else
        {
            if (method == 1)
                exit_code = fill_mtx(matrix);
            else if (method == 2)
                exit_code = fill_mtx_by_coords(matrix);
            else if (method == 3)
                fill_mtx_auto(matrix);
        }
    }
    return exit_code;
}

int alloc_mtx(mtx_t *matrix)
{
    int exit_code = OK;
    matrix->mtx = calloc(matrix->rows, sizeof(int *));
    if (!matrix->mtx)
        exit_code = MTX_ALLOC_ERR;
    else
    {
        for (size_t i = 0; i < matrix->rows; i++)
        {
            matrix->mtx[i] = calloc(matrix->cols, sizeof(int));
            if (!matrix->mtx[i])
            {
                free_mtx(*matrix);
                exit_code = MTX_ALLOC_ERR;
            }
        }
    }
    return exit_code;
}

void print_mtx(mtx_t matrix)
{
    puts("Матрица:");
    for (size_t i = 0; i < matrix.rows; i++)
        print_arr(matrix.mtx[i], matrix.cols);
}

void free_mtx(mtx_t matrix)
{
    if (matrix.mtx != NULL)
    {
        for (size_t i = 0; i < matrix.rows; i++)
            if (matrix.mtx[i] != NULL)
                free(matrix.mtx[i]);
        free(matrix.mtx);
    }
}

int input_mtx_size(mtx_t *matrix)
{
    int exit_code = OK;
    puts("Введите кол-во строк матрицы:");
    if (scanf("%zu", &matrix->rows) != 1 || !(matrix->rows > 0 && matrix->rows <= ROWS))
        exit_code = INVALID_MTX_ROWS;
    else
    {
        puts("Введите кол-во столбцов матрицы:");
        if (scanf("%zu", &matrix->cols) != 1 || !(matrix->cols > 0 && matrix->cols <= COLS))
            exit_code = INVALID_MTX_COLS;
    }
    return exit_code;
}

int fill_mtx(mtx_t *matrix)
{
    int exit_code = OK;
    puts("Введите матрицу стандартным способом:");
    for (size_t i = 0; i < matrix->rows; i++)
        for (size_t j = 0; j < matrix->cols; j++)
            if (scanf("%d", &matrix->mtx[i][j]) != 1)
                exit_code = INVALID_MTX_ELEM;
    return exit_code;
}

int fill_mtx_by_coords(mtx_t *matrix)
{
    int exit_code = OK;
    puts("Введите ненулевые элементы матрицы координатным способом:");
    int is_running = 1;
    do
    {
        size_t i, j;
        printf("Введите индекс строки (от 0 до %zu):\n", matrix->rows - 1);
        if (scanf("%zu", &i) != 1 || !(i <= matrix->rows - 1))
            exit_code = INVALID_MTX_ROW_IND;
        else
        {
            printf("Введите индекс столбца (от 0 до %zu):\n", matrix->cols - 1);
            if (scanf("%zu", &j) != 1 || !(j <= matrix->cols - 1))
                exit_code = INVALID_MTX_COL_IND;
            else
            {
                puts("Введите элемент матрицы:");
                if (scanf("%d", &matrix->mtx[i][j]) != 1)
                    exit_code = INVALID_MTX_ELEM;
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
        }
    } while (is_running && exit_code == OK);
    return exit_code;
}

void fill_mtx_auto(mtx_t *matrix)
{
    for (size_t i = 0; i < matrix->rows; i++)
        for (size_t j = 0; j < matrix->cols; j++)
            matrix->mtx[i][j] = 1; // rand() % MTX_ELEM;
    puts("Матрица заполнилась автоматически.");
}