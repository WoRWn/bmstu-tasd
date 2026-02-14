#ifndef FILE_OP_H
#define FILE_OP_H

#include <stdio.h>

exit_t file_open(FILE **file, const char *filename, const char *mode);
void file_close(FILE **file);

#endif
