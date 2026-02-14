#include "defines.h"
#include "file_op.h"

exit_t file_open(FILE **file, const char *filename, const char *mode)
{
    exit_t exit_code = OK;
    *file = fopen(filename, mode);
    if (!*file)
        exit_code = INVALID_FILE;
    return exit_code;
}

void file_close(FILE **file)
{
    fclose(*file);
    *file = NULL;
}
