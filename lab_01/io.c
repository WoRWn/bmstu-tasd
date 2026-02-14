#include "defines.h"
#include "parse_op.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

int input_nums(number_t *num_1, number_t *num_2)
{
    int exit_code = OK_EXIT_CODE;
    puts("Умножение действительного числа в экспоненциальной форме на целое число.");
    char line_1[LINE_LEN + 1];
    puts("Введите действительное число в формате ±m₁.m₂E±k (m₁+m₂ до 40, k до 5 значащих цифр):");
    puts("±---------1---------2---------3---------4E±-----");
    if (fgets(line_1, sizeof(line_1), stdin) == NULL)
        exit_code = INVALID_INPUT_EXIT_CODE;
    else
    {
        line_1[strcspn(line_1, "\n")] = '\0';
        exit_code = parse_real(line_1, num_1);
    }
    char line_2[LINE_LEN + 1];
    if (exit_code == OK_EXIT_CODE)
    {
        puts("Введите целое число в формате ±m (m до 30 цифр):");
        puts("±---------1---------2---------3");
        if (fgets(line_2, sizeof(line_2), stdin) == NULL)
            exit_code = INVALID_INPUT_EXIT_CODE;
        else
        {
            line_2[strcspn(line_2, "\n")] = '\0';
            exit_code = parse_int(line_2, num_2);
        }
    }
    return exit_code;
}

void output_result(number_t result)
{
    puts("Результат в нормализованном формате ±0.m E ±k (m до 30, k до 5 цифр):");
    printf("%c0.", result.sign);
    for (size_t i = result.mant_len; i > 0; i--)
        printf("%d", result.mant[i - 1]);
    printf(" E %+d\n", result.order);
}

void output_errors(int exit_code)
{
    if (exit_code == INVALID_INPUT_EXIT_CODE)
        puts("Некорректный формат ввода.");
    else if (exit_code == MANTISSA_OVERFLOW_EXIT_CODE)
        puts("Превышена допустимая длина значащей части действительного числа или его мантиссы.");
    else if (exit_code == ORDER_OVERFLOW_EXIT_CODE)
        puts("Превышена допустимая длина порядка.");
    else if (exit_code == INT_OVERFLOW_EXIT_CODE)
        puts("Превышена допустимая длина целого числа.");
    else if (exit_code == MACHINE_ZERO_EXIT_CODE)
        puts("При вычислении результата достигнут машинный ноль.");
    else if (exit_code == MACHINE_INF_EXIT_CODE)
        puts("При вычислении результата достигнута машинная бесконечность.");
}
