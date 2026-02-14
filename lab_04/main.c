/*
Гаев Дмитрий ИУ7-34Б Лабораторная работа 4 Вариант 8

Создать программу работы со стеком, выполняющую операции
добавления, удаления элементов и вывод текущего состояния стека.
Реализовать стек:
а) статическим массивом;
б) списком.
Ввести целые числа в 2 стека. Используя третий
стек отсортировать все введенные данные.
*/

#include "defines.h"
#include "measure.h"
#include "menu.h"
#include "stack_array.h"
#include "stack_list.h"
#include <stdio.h>

static void print_errors(exit_t exit_code);

int main(void)
{
    exit_t exit_code = OK;
    int is_running = 1;
    do
    {
        int command;
        print_menu();
        if (scanf("%d", &command) != 1 || command < 0 || command > 3)
        {
            puts("Некорректный ввод команды меню программы.");
        }
        else if (command == 0)
            is_running = 0;
        else if (command == 1)
            exit_code = process_stack_array();
        else if (command == 2)
            exit_code = process_stack_list();
        else if (command == 3)
            exit_code = measure_sort_stacks();

    } while (is_running);
    if (exit_code != OK)
        print_errors(exit_code);
    return exit_code;
}

static void print_errors(exit_t exit_code)
{
    if (exit_code == ALLOC_STACK_ERR)
        puts("Ошибка выделения памяти под элемент стека.");
}
