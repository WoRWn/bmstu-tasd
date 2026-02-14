#include "sparse_mtx.h"
#include "arr.h"
#include "change_mtx.h"
#include "mtx.h"
#include "stdio.h"
#include <stdlib.h>

static int fill_sparse_mtx(sparse_mtx_t *matrix);
static int fill_mtx_by_coords(sparse_mtx_t *matrix);
static int fill_sparse_mtx_auto(sparse_mtx_t *matrix);

int input_sparse_mtx(sparse_mtx_t *matrix)
{
    int exit_code = OK;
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
            exit_code = fill_sparse_mtx(matrix);
        else if (method == 2)
            exit_code = fill_mtx_by_coords(matrix);
        else if (method == 3)
            exit_code = fill_sparse_mtx_auto(matrix);
    }
    return exit_code;
}

int alloc_sparse_mtx(sparse_mtx_t *matrix)
{
    int exit_code = OK;
    matrix->values = calloc(matrix->nz_size, sizeof(int));
    if (!matrix->values)
        exit_code = MTX_ALLOC_ERR;
    else
    {
        matrix->row_ind = calloc(matrix->nz_size, sizeof(int));
        if (!matrix->row_ind)
            exit_code = MTX_ALLOC_ERR;
        else
        {
            matrix->col_ptr = calloc(matrix->cols + 1, sizeof(int));
            if (!matrix->col_ptr)
                exit_code = MTX_ALLOC_ERR;
        }
    }
    return exit_code;
}

void print_sparse_mtx(sparse_mtx_t matrix)
{
    if (matrix.nz_size != 0)
    {
        puts("Вектор значений:");
        print_arr(matrix.values, matrix.nz_size);
        puts("Вектор индексов строк соответствующих значений:");
        print_arr(matrix.row_ind, matrix.nz_size);
        puts("Вектора индексов значений с которых начинается номер столбца:");
        print_arr(matrix.col_ptr, matrix.cols + 1);
    }
    else
        puts("Матрица состоит только из нулевых значений.");
}

void free_sparse_mtx(sparse_mtx_t matrix)
{
    if (matrix.values != NULL)
        free(matrix.values);
    if (matrix.row_ind != NULL)
        free(matrix.row_ind);
    if (matrix.col_ptr != NULL)
        free(matrix.col_ptr);
}

int input_sparse_mtx_size(sparse_mtx_t *matrix)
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

int fill_sparse_mtx(sparse_mtx_t *matrix)
{
    int exit_code = OK;
    mtx_t temp_mtx;
    temp_mtx.rows = matrix->rows;
    temp_mtx.cols = matrix->cols;
    exit_code = alloc_mtx(&temp_mtx);
    if (exit_code == OK)
    {
        puts("Введите матрицу:");
        for (size_t i = 0; i < temp_mtx.rows && exit_code == OK; i++)
            for (size_t j = 0; j < temp_mtx.cols && exit_code == OK; j++)
                if (scanf("%d", &temp_mtx.mtx[i][j]) != 1)
                    exit_code = INVALID_MTX_ELEM;
    }
    if (exit_code == OK)
        regular_to_sparse_mtx(temp_mtx, matrix);
    free_mtx(temp_mtx);
    return exit_code;
}

int fill_mtx_by_coords(sparse_mtx_t *matrix)
{
    int exit_code = OK;
    mtx_t temp_mtx;
    temp_mtx.rows = matrix->rows;
    temp_mtx.cols = matrix->cols;
    exit_code = alloc_mtx(&temp_mtx);
    if (exit_code == OK)
    {
        puts("Введите ненулевые элементы матрицы координатным способом:");
        int is_running = 1;
        do
        {
            size_t i, j;
            printf("Введите индекс строки (от 0 до %zu):\n", temp_mtx.rows - 1);
            if (scanf("%zu", &i) != 1 || !(i <= temp_mtx.rows - 1))
                exit_code = INVALID_MTX_ROW_IND;
            else
            {
                printf("Введите индекс столбца (от 0 до %zu):\n", temp_mtx.cols - 1);
                if (scanf("%zu", &j) != 1 || !(j <= temp_mtx.cols - 1))
                    exit_code = INVALID_MTX_COL_IND;
                else
                {
                    puts("Введите элемент матрицы:");
                    if (scanf("%d", &temp_mtx.mtx[i][j]) != 1)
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
    }
    if (exit_code == OK)
        exit_code = regular_to_sparse_mtx(temp_mtx, matrix);
    free_mtx(temp_mtx);
    return exit_code;
}

int fill_sparse_mtx_auto(sparse_mtx_t *matrix)
{
    int exit_code = OK;
    mtx_t temp_mtx;
    temp_mtx.rows = matrix->rows;
    temp_mtx.cols = matrix->cols;
    exit_code = alloc_mtx(&temp_mtx);
    if (exit_code == OK)
        for (size_t i = 0; i < temp_mtx.rows; i++)
            for (size_t j = 0; j < temp_mtx.cols; j++)
                temp_mtx.mtx[i][j] = rand() % MTX_ELEM;
    if (exit_code == OK)
        exit_code = regular_to_sparse_mtx(temp_mtx, matrix);
    if (exit_code == OK)
        puts("Матрица заполнилась автоматически.");
    free_mtx(temp_mtx);
    return exit_code;
}
