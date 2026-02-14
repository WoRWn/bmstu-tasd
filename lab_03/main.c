/*
Лабораторная работа 3 вариант 4
Гаев Дмитрий ИУ7-34Б

Разреженная (содержащая много нулей) матрица хранится в форме 3-х объектов
(CSC):
- вектор A содержит значения ненулевых элементов;
- вектор IA содержит номера строк для элементов вектора A;
- вектор JA, в элементе Nk которого находится номер компонент в A и IA, с
которых начинается описание столбца Nk матрицы A.
Вектор-строка хранится в 2х объектах:
- вектор В, содержащий значения ненулевых элементов
- вектор JB, параллельный вектору B, содержащий индексы ненулевых
элементов
Смоделировать операцию умножения вектора-строки на матрицу:
1. Хранящихся в приведенных выше форматах, применяя алгоритм
работы со сжатыми объектами, с получением результата в форме
хранения вектора.
2. Хранящихся в стандартной форме, применяя стандартный алгоритм
работы с матрицами.
3. Сравнить время выполнения операций и объем памяти при
использовании этих 2-х алгоритмов при различном проценте заполнения
матриц
*/

#include "change_mtx.h"
#include "change_vector.h"
#include "defines.h"
#include "measure.h"
#include "menu.h"
#include "mtx.h"
#include "mult.h"
#include "sparse_mtx.h"
#include "sparse_vector.h"
#include "vector.h"
#include <stdio.h>

static void print_err(int exit_code);

int main(void)
{
    int exit_code = OK;
    int task;

    int is_running = 1;
    do
    {
        print_menu();
        exit_code = get_task(&task);
        if (exit_code == OK)
        {
            mtx_t matrix;
            sparse_mtx_t sparse_matrix;
            vect_t vector;
            sparse_vect_t sparse_vector;
            if (task == 0)
                is_running = 0;
            else if (task == 1)
            {
                exit_code = input_vector(&vector);
                if (exit_code == OK)
                {
                    if (vector.size <= STANDART_SIZE)
                        print_vector(vector);
                    else
                    {
                        exit_code = regular_to_sparse_vector(vector, &sparse_vector);
                        if (exit_code == OK)
                            print_sparse_vector(sparse_vector);
                        free_sparse_vector(sparse_vector);
                    }
                }

                if (exit_code == OK)
                {
                    exit_code = input_mtx_size(&matrix);
                    if (exit_code == OK && vector.size != matrix.rows)
                        exit_code = NOT_EQUAL_SIZES_ERR;
                    else if (exit_code == OK)
                        exit_code = input_mtx(&matrix);
                }

                if (exit_code == OK)
                {
                    if (matrix.rows <= STANDART_ROWS && matrix.cols <= STANDART_COLS)
                        print_mtx(matrix);
                    else
                    {
                        exit_code = regular_to_sparse_mtx(matrix, &sparse_matrix);
                        if (exit_code == OK)
                            print_sparse_mtx(sparse_matrix);
                        free_sparse_mtx(sparse_matrix);
                    }
                }

                if (exit_code == OK)
                {
                    vect_t result;
                    exit_code = mult_vect_mtx(vector, matrix, &result);
                    if (exit_code == OK && result.size <= STANDART_SIZE)
                    {
                        puts("РЕЗУЛЬТАТ:");
                        print_vector(result);
                    }
                    else if (exit_code == OK)
                    {
                        puts("РЕЗУЛЬТАТ:");
                        exit_code = regular_to_sparse_vector(result, &sparse_vector);
                        if (exit_code == OK)
                            print_sparse_vector(sparse_vector);
                        free_sparse_vector(sparse_vector);
                    }
                    free_vector(result);
                }
                free_vector(vector);
                free_mtx(matrix);
            }
            else if (task == 2)
            {
                exit_code = input_sparse_vector(&sparse_vector);

                if (exit_code == OK)
                {
                    if (sparse_vector.size <= STANDART_SIZE)
                    {
                        vector.size = sparse_vector.size;
                        exit_code = sparse_to_regular_vector(sparse_vector, &vector);
                        if (exit_code == OK)
                            print_vector(vector);
                        free_vector(vector);
                    }
                    else
                        print_sparse_vector(sparse_vector);
                }

                if (exit_code == OK)
                {
                    exit_code = input_sparse_mtx_size(&sparse_matrix);
                    if (exit_code == OK && sparse_vector.size != sparse_matrix.rows)
                        exit_code = NOT_EQUAL_SIZES_ERR;
                    else if (exit_code == OK)
                        exit_code = input_sparse_mtx(&sparse_matrix);
                }

                if (exit_code == OK)
                {
                    if (sparse_matrix.rows <= STANDART_ROWS && sparse_matrix.cols <= STANDART_COLS)
                    {
                        matrix.rows = sparse_matrix.rows;
                        matrix.cols = sparse_matrix.cols;
                        exit_code = sparse_to_regular_mtx(sparse_matrix, &matrix);
                        if (exit_code == OK)
                            print_mtx(matrix);
                        free_mtx(matrix);
                    }
                    else
                        print_sparse_mtx(sparse_matrix);
                }

                if (exit_code == OK)
                {
                    sparse_vect_t result;
                    exit_code = mult_sparse_vect_mtx(sparse_vector, sparse_matrix, &result);
                    if (exit_code == OK && result.size <= STANDART_SIZE)
                    {
                        puts("РЕЗУЛЬТАТ:");
                        vector.size = result.size;
                        exit_code = sparse_to_regular_vector(result, &vector);
                        if (exit_code == OK)
                            print_vector(vector);
                        free_vector(vector);
                    }
                    else if (exit_code == OK)
                    {
                        puts("РЕЗУЛЬТАТ:");
                        print_sparse_vector(result);
                    }
                    free_sparse_vector(result);
                }
                free_sparse_vector(sparse_vector);
                free_sparse_mtx(sparse_matrix);
            }
            else if (task == 3)
                exit_code = measure_mult(vector, matrix, sparse_vector, sparse_matrix);
        }
    } while (is_running && exit_code == OK);
    if (exit_code != OK)
        print_err(exit_code);
    return exit_code;
}

void print_err(int exit_code)
{
    switch (exit_code)
    {
        case MENU_ERR:
            puts("Некорректный ввод команды в меню.");
            break;
        case MTX_ALLOC_ERR:
            puts("Ошибка выделения памяти под матрицу.");
            break;
        case INVALID_MTX_ROWS:
            puts("Некорректный ввод кол-ва строк матрицы.");
            break;
        case INVALID_MTX_COLS:
            puts("Некорректный ввод кол-ва столбцов матрицы.");
            break;
        case FILL_METHOD_ERR:
            puts("Некорректный ввод команды в меню выбора метода записи элементов.");
            break;
        case INVALID_MTX_ELEM:
            puts("Некорректный ввод элемента матрицы.");
            break;
        case INVALID_MTX_ROW_IND:
            puts("Некорректный ввод индекса строки матрицы.");
            break;
        case INVALID_MTX_COL_IND:
            puts("Некорректный ввод индекса столбца матрицы.");
            break;
        case INVALID_CHOICE:
            puts("Некорректный выбор команды в меню координатного метода записи элементов.");
            break;
        case INVALID_VECTOR_SIZE:
            puts("Некорректный ввод размера вектора.");
            break;
        case VECTOR_ALLOC_ERR:
            puts("Ошибка выделения памяти под вектор.");
            break;
        case INVALID_VECTOR_ELEM:
            puts("Некорректный ввод элемента вектора.");
            break;
        case INVALID_VECTOR_IND:
            puts("Некорректный ввод индекса вектора.");
            break;
        case NOT_EQUAL_SIZES_ERR:
            puts("Кол-во строк матрицы не равно размеру вектора.");
            break;
    }
}