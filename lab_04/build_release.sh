#!/usr/bin/env bash

gcc -c ./*.c -std=c99 -Werror -Wall -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla
gcc ./*.o -o app.exe -lm
