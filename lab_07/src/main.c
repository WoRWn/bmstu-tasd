#include <stdio.h>
#include "defines.h"
#include "menu.h"

int main(void)
{
    exit_t exit_code = OK;
    exit_code = parse_command();
    if (exit_code == ALLOC_ERR)
        puts("Ошибка выделения памяти.");
    return exit_code;
}
