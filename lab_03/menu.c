#include "defines.h"
#include <stdio.h>

void print_menu(void)
{
    puts("");
    puts("МЕНЮ ПРОГРАММЫ:");
    puts("0 - Выйти из программы.");
    puts("1 - Умножение вектора-строки на матрицу, используя стандартный алгоритм.");
    puts("2 - Умножение вектора-строки на матрицу, хранящихся в особой форме.");
    puts("3 - Произвести замеры времени умножения разными алгоритмами при различном проценте заполнения матриц.");
    puts("");
}

int get_task(int *task)
{
    int exit_code = OK;
    puts("Выберите пункт меню:");
    if (scanf("%d", task) != 1)
        exit_code = MENU_ERR;
    else if (*task < 0 || *task > 3)
        exit_code = MENU_ERR;
    return exit_code;
}