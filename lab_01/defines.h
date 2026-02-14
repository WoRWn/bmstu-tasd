#ifndef DEFINES_H
#define DEFINES_H

#include <stdio.h>

enum exit_codes
{
    OK_EXIT_CODE,
    INVALID_INPUT_EXIT_CODE,
    MANTISSA_OVERFLOW_EXIT_CODE,
    ORDER_OVERFLOW_EXIT_CODE,
    INT_OVERFLOW_EXIT_CODE,
    MACHINE_ZERO_EXIT_CODE,
    MACHINE_INF_EXIT_CODE
};

enum lims
{
    LINE_LEN = 200,
    MANT_LEN = 40,
    INT_LEN = 30,
    ORDER_LEN = 5,
    RESULT_LEN = 30,
};

typedef struct
{
    char sign;
    int mant[MANT_LEN * 2];
    size_t mant_len;
    int order;
} number_t;

#endif
