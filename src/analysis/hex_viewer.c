#include "minibin.h"
#include <ctype.h>
#include <inttypes.h>
#include <stdio.h>

int mb_print_hex(int fd, uint64_t file_size, uint64_t offset, size_t length)
{
    unsigned char data[16];
    size_t n, i;
    uint64_t pos = offset;

    if (offset > file_size)
        return (MB_FAIL);
    if ((uint64_t)length > file_size - offset)
        length = (size_t)(file_size - offset);
    while (length > 0)
    {
        n = length > sizeof(data) ? sizeof(data) : length;
        if (mb_read_at(fd, data, n, pos) != MB_OK)
            return (MB_ERROR);
        printf("%08" PRIx64 "  ", pos);
        for (i = 0; i < 16; ++i)
        {
            if (i < n) printf("%02x ", data[i]);
            else printf("   ");
            if (i == 7) putchar(' ');
        }
        printf(" |");
        for (i = 0; i < n; ++i)
            putchar(isprint(data[i]) ? data[i] : '.');
        for (; i < 16; ++i) putchar(' ');
        printf("|\n");
        pos += n;
        length -= n;
    }
    return (MB_OK);
}
