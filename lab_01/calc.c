#include "calc.h"
#include "defines.h"
#include <math.h>
#include <stdio.h>

#define BASE 10

int product(number_t num_1, number_t num_2, number_t *result)
{
    int exit_code = OK_EXIT_CODE;
    result->sign = (num_1.sign == num_2.sign) ? '+' : '-';

    result->mant_len = num_1.mant_len + num_2.mant_len;
    for (size_t i = 0; i < result->mant_len; i++)
        result->mant[i] = 0;

    for (size_t i = 0; i < num_1.mant_len; i++)
        for (size_t j = 0; j < num_2.mant_len; j++)
        {
            result->mant[i + j] += num_1.mant[i] * num_2.mant[j];
        }

    int carry = 0;
    for (size_t i = 0; i < result->mant_len; i++)
    {
        int cur_val = result->mant[i] + carry;
        result->mant[i] = cur_val % BASE;
        carry = cur_val / BASE;
    }
    if (carry > 0)
        result->mant[result->mant_len++] = carry;

    result->order = num_1.order + num_2.order + result->mant_len - (num_1.mant_len + num_2.mant_len);

    while (result->mant_len > 1 && result->mant[result->mant_len - 1] == 0)
    {
        result->mant_len--;
        result->order--;
    }
    int overflow = (int)result->mant_len - RESULT_LEN;
    overflow = (overflow >= 0) ? overflow : 0;
    for (size_t i = 0; i < (size_t)overflow; i++)
    {
        if (result->mant[i] >= BASE / 2)
        {
            size_t carry_pos = i + 1;
            result->mant[carry_pos]++;
            while (carry_pos < result->mant_len - 1 && result->mant[carry_pos] >= BASE)
            {
                result->mant[carry_pos++] = 0;
                result->mant[carry_pos]++;
            }
        }
        result->mant[i] = 0;
    }
    if (result->mant[result->mant_len - 1] >= BASE)
    {
        result->mant[result->mant_len - 1] = 0;
        for (size_t i = 1; i < result->mant_len; i++)
            result->mant[i - 1] = result->mant[i];
        result->mant[result->mant_len - 1] = 1;
        result->order++;
    }

    size_t new_start = 0;
    while (new_start < result->mant_len - 1 && result->mant[new_start] == 0)
        new_start++;

    if (new_start > 0)
    {
        for (size_t i = 0; i < result->mant_len - new_start; i++)
        {
            result->mant[i] = result->mant[new_start + i];
        }
        result->mant_len -= new_start;
    }

    if (result->mant_len == 1 && result->mant[0] == 0)
    {
        result->sign = '+';
        result->order = 0;
    }
    if (result->order >= pow(10, ORDER_LEN))
        exit_code = MACHINE_INF_EXIT_CODE;
    else if (result->order <= -pow(10, ORDER_LEN))
        exit_code = MACHINE_ZERO_EXIT_CODE;
    return exit_code;
}
