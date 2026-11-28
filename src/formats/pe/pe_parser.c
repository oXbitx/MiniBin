#include "minibin.h"
#include <inttypes.h>
#include <stdio.h>
#include <stdint.h>

static uint16_t u16(const unsigned char *p)
{
    return ((uint16_t)p[0] | (uint16_t)((uint16_t)p[1] << 8));
}

static uint32_t u32(const unsigned char *p)
{
    return ((uint32_t)p[0] | ((uint32_t)p[1] << 8)
        | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24));
}

int mb_analyze_pe(int fd, uint64_t file_size, int verbose)
{
    unsigned char dos[64], sig[4], coff[20], opt[2];
    uint32_t peoff;
    uint16_t sections, opt_size, machine;

    if (file_size < sizeof(dos) || mb_read_at(fd, dos, sizeof(dos), 0) != MB_OK
        || dos[0] != 'M' || dos[1] != 'Z')
        return (MB_FAIL);
    peoff = u32(dos + 0x3c);
    if ((uint64_t)peoff > file_size || file_size - peoff < 24
        || mb_read_at(fd, sig, 4, peoff) != MB_OK
        || sig[0] != 'P' || sig[1] != 'E' || sig[2] != 0 || sig[3] != 0)
    {
        printf("Invalid PE signature or e_lfanew offset.\n");
        return (MB_FAIL);
    }
    if (mb_read_at(fd, coff, sizeof(coff), (uint64_t)peoff + 4) != MB_OK)
        return (MB_FAIL);
    machine = u16(coff);
    sections = u16(coff + 2);
    opt_size = u16(coff + 16);
    printf("Format: PE\nMachine: 0x%04x\nSections: %u\n", machine, sections);
    printf("Optional header size: %u\n", opt_size);
    if (opt_size >= 2 && (uint64_t)peoff + 24 + opt_size <= file_size
        && mb_read_at(fd, opt, 2, (uint64_t)peoff + 24) == MB_OK)
    {
        if (u16(opt) == 0x10b)
            printf("Optional header: PE32\n");
        else if (u16(opt) == 0x20b)
            printf("Optional header: PE32+\n");
        else
            printf("Optional header magic: 0x%04x (unknown)\n", u16(opt));
    }
    else
        printf("Optional header: absent or truncated\n");
    if (verbose)
        printf("PE header offset: 0x%08" PRIx32 "\nFile size: %" PRIu64 " bytes\n", peoff, file_size);
    return (MB_OK);
}
