#include "minibin.h"
#include <ctype.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

int mb_print_strings(int fd, uint64_t file_size, size_t min_length)
{
    unsigned char buffer[4096];
    char *str;
    size_t used = 0, i, n;
    uint64_t offset = 0, start = 0;

    if (min_length == 0) min_length = 4;
    str = malloc((size_t)(file_size < SIZE_MAX - 1 ? file_size + 1 : 0));
    if (!str) return (MB_ERROR);
    while (offset < file_size)
    {
        n = file_size - offset > sizeof(buffer) ? sizeof(buffer) : (size_t)(file_size - offset);
        if (mb_read_at(fd, buffer, n, offset) != MB_OK)
        {
            free(str);
            return (MB_ERROR);
        }
        for (i = 0; i < n; ++i)
        {
            if (buffer[i] >= 32 && buffer[i] <= 126)
            {
                if (used == 0) start = offset + i;
                str[used++] = (char)buffer[i];
            }
            else
            {
                if (used >= min_length)
                {
                    str[used] = '\0';
                    printf("%08" PRIx64 "  %s\n", start, str);
                }
                used = 0;
            }
        }
        offset += n;
    }
    if (used >= min_length)
    {
        str[used] = '\0';
        printf("%08" PRIx64 "  %s\n", start, str);
    }
    free(str);
    return (MB_OK);
}
