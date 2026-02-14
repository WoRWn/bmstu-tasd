/*
Гаев Дмитрий ИУ7-34Б
Лабораторная работа №1 Вариант №2
Умножение действительного числа в формате ±m₁.m₂E±k (m₁+m₂ до 40, k до 5 значащих цифр)
на целое число в формате ±m (m до 30 цифр).
Результат выводится в нормализованном формате ±0.m E ±k (m до 30, k до 5 значащих цифр).
*/

#include "calc.h"
#include "defines.h"
#include "io.h"
#include <stdio.h>

int main(void)
{
    int exit_code = OK_EXIT_CODE;
    number_t num_1;
    number_t num_2;
    exit_code = input_nums(&num_1, &num_2);
    number_t result;
    if (exit_code == OK_EXIT_CODE)
        exit_code = product(num_1, num_2, &result);
    if (exit_code == OK_EXIT_CODE)
        output_result(result);
    else
        output_errors(exit_code);
    return exit_code;
}
