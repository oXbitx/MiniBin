#include "minibin.h"
#include <elf.h>
#include <stdint.h>

int mb_detect_format(int fd, t_mb_format *format)
{
    unsigned char magic[4];

    if (!format)
        return (MB_ERROR);
    *format = MB_FORMAT_UNKNOWN;
    if (mb_read_at(fd, magic, sizeof(magic), 0) != MB_OK)
        return (MB_FAIL);
    if (magic[0] == 0x7f && magic[1] == 'E'
        && magic[2] == 'L' && magic[3] == 'F')
        *format = MB_FORMAT_ELF;
    else if (magic[0] == 'M' && magic[1] == 'Z')
        *format = MB_FORMAT_PE;
    return (MB_OK);
}

const char *mb_format_name(t_mb_format format)
{
    if (format == MB_FORMAT_ELF)
        return ("ELF");
    if (format == MB_FORMAT_PE)
        return ("PE/COFF");
    return ("Unknown");
}
