#include "parse_op.h"
#include "ctype.h"
#include "defines.h"
#include "stddef.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void parse_sign_part(char **ptr, char *sign);
static int parse_mant_part(char **ptr, char *mant_part, ptrdiff_t *shift);
static int parse_order_part(char **ptr, int *order);
static int parse_int_part(char **ptr, char *int_part, int *shift);

int parse_real(char *line, number_t *num)
{
    int exit_code = OK_EXIT_CODE;

    char *ptr = line;
    char mant_part[LINE_LEN + 1] = "\0";

    char sign = '+';
    parse_sign_part(&ptr, &sign);

    ptrdiff_t shift;
    if (exit_code == OK_EXIT_CODE)
        exit_code = parse_mant_part(&ptr, mant_part, &shift);

    int order = 0;
    if (exit_code == OK_EXIT_CODE)
        exit_code = parse_order_part(&ptr, &order);

    if (exit_code == OK_EXIT_CODE)
    {
        num->sign = sign;
        num->mant_len = strlen(mant_part);
        for (size_t i = num->mant_len; i > 0; i--)
        {
            num->mant[num->mant_len - i] = atoi(mant_part + i - 1);
            mant_part[i - 1] = '\0';
        }
        if (num->mant_len == 1 && num->mant[0] == 0)
            num->order = 0;
        else
            num->order = order + shift;
    }
    return exit_code;
}

int parse_int(char *line, number_t *num)
{
    int exit_code = OK_EXIT_CODE;

    char *ptr = line;
    char int_part[INT_LEN + 1] = "\0";

    char sign = '+';
    parse_sign_part(&ptr, &sign);

    int shift = 0;
    exit_code = parse_int_part(&ptr, int_part, &shift);

    if (exit_code == OK_EXIT_CODE)
    {
        num->sign = sign;
        num->mant_len = strlen(int_part);
        for (size_t i = num->mant_len; i > 0; i--)
        {
            num->mant[num->mant_len - i] = atoi(int_part + i - 1);
            int_part[i - 1] = '\0';
        }
        if (num->mant_len == 1 && num->mant[0] == 0)
            num->order = 0;
        else
            num->order = num->mant_len + shift;
    }
    return exit_code;
}

void parse_sign_part(char **ptr, char *sign)
{
    if (**ptr == '+' || **ptr == '-')
    {
        *sign = **ptr;
        (*ptr)++;
    }
}

int parse_mant_part(char **ptr, char *mant_part, ptrdiff_t *shift)
{
    int exit_code = OK_EXIT_CODE;
    int dot_cnt = 0;
    size_t mant_len = 0;
    char *sign_num_ptr = NULL;
    char *dot_ptr = NULL;
    while (exit_code == OK_EXIT_CODE && **ptr != '\0' && **ptr != 'e' && **ptr != 'E')
    {
        if (**ptr == '.')
            if (dot_cnt >= 1)
                exit_code = INVALID_INPUT_EXIT_CODE;
            else
            {
                dot_ptr = *ptr;
                dot_cnt++;
            }
        else if (isdigit(**ptr))
        {
            if (**ptr != '0' && sign_num_ptr == NULL)
                sign_num_ptr = *ptr;
            if (mant_len < LINE_LEN)
                mant_part[mant_len++] = **ptr;
            else
                exit_code = INVALID_INPUT_EXIT_CODE;
        }
        else
            exit_code = INVALID_INPUT_EXIT_CODE;
        (*ptr)++;
    }
    if (exit_code == OK_EXIT_CODE && (dot_cnt == 0 || mant_len == 0))
        exit_code = INVALID_INPUT_EXIT_CODE;
    if (exit_code == OK_EXIT_CODE)
    {
        size_t unsign_cnt = 0;
        char *cur_ptr = mant_part;
        while (*cur_ptr != '\0' && *cur_ptr == '0')
        {
            cur_ptr++;
            unsign_cnt++;
        }
        if (mant_len - unsign_cnt > MANT_LEN || *ptr - dot_ptr - 1 > MANT_LEN)
            exit_code = MANTISSA_OVERFLOW_EXIT_CODE;
        else
        {
            for (size_t i = 0; i < unsign_cnt; i++)
            {
                mant_part[i] = mant_part[i + unsign_cnt];
                mant_len--;
            }
            cur_ptr = mant_part + mant_len - 1;
            while (mant_len > 0 && *cur_ptr == '0')
            {
                mant_part[mant_len - 1] = '\0';
                cur_ptr--;
                mant_len--;
            }
            if (sign_num_ptr == NULL)
            {
                mant_part[0] = '0';
                mant_part[1] = '\0';
                mant_len = 1;
                *shift = 0;
            }
            else
            {
                *shift = dot_ptr - sign_num_ptr;
                if (*shift < 0)
                    (*shift)++;
            }
        }
    }
    return exit_code;
}

int parse_order_part(char **ptr, int *order)
{
    int exit_code = OK_EXIT_CODE;
    size_t order_len = 0;
    if (exit_code == OK_EXIT_CODE && (**ptr == 'e' || **ptr == 'E'))
    {
        (*ptr)++;
        char *start_order = *ptr;
        if (**ptr == '+' || **ptr == '-')
            (*ptr)++;
        while (exit_code == OK_EXIT_CODE && **ptr != '\0')
        {
            if (isdigit(**ptr))
                if (order_len < ORDER_LEN)
                    order_len++;
                else
                    exit_code = ORDER_OVERFLOW_EXIT_CODE;
            else
                exit_code = INVALID_INPUT_EXIT_CODE;
            (*ptr)++;
        }
        if (exit_code == OK_EXIT_CODE)
            *order = atoi(start_order);
    }
    return exit_code;
}

int parse_int_part(char **ptr, char *int_part, int *shift)
{
    int exit_code = OK_EXIT_CODE;
    size_t number_len = 0;
    while (**ptr != '\0')
    {
        if (isdigit(**ptr))
            if (number_len < INT_LEN)
                int_part[number_len++] = **ptr;
            else
                exit_code = INT_OVERFLOW_EXIT_CODE;
        else
            exit_code = INVALID_INPUT_EXIT_CODE;
        (*ptr)++;
    }
    while (number_len > 1 && int_part[number_len - 1] == '0')
    {
        int_part[number_len - 1] = '\0';
        number_len--;
        (*shift)++;
    }
    return exit_code;
}
