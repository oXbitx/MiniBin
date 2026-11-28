#include "minibin.h"
#include <math.h>
#include <stdio.h>

int mb_print_entropy(int fd, uint64_t file_size)
{
    unsigned char buf[8192];
    uint64_t counts[256] = {0};
    uint64_t offset = 0, total = 0;
    size_t i, n;
    double entropy = 0.0, p;

    while (offset < file_size)
    {
        n = file_size - offset > sizeof(buf) ? sizeof(buf) : (size_t)(file_size - offset);
        if (mb_read_at(fd, buf, n, offset) != MB_OK)
            return (MB_ERROR);
        for (i = 0; i < n; ++i) counts[buf[i]]++;
        total += n;
        offset += n;
    }
    if (total == 0)
    {
        printf("Entropy: 0.0000 bits/byte (empty file)\n");
        return (MB_OK);
    }
    for (i = 0; i < 256; ++i)
    {
        if (counts[i])
        {
            p = (double)counts[i] / (double)total;
            entropy -= p * (log(p) / log(2.0));
        }
    }
    printf("Shannon entropy: %.4f bits/byte (maximum 8.0000)\n", entropy);
    return (MB_OK);
}
