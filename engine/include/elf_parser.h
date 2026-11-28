#ifndef ELF_PARSER_H
# define ELF_PARSER_H

# include "binary_reader.h"
# include <elf.h>

# define ELF32 1
# define ELF64 2

# define LITTLE 1
# define BIG 2


#define EV_CURRENT 1

typedef struct s_elf64_header
{
    unsigned char e_ident[16];
    uint16_t      e_type;
    uint16_t      e_machine;
    uint32_t      e_version;
    uint64_t      e_entry;
    uint64_t      e_phoff;
    uint64_t      e_shoff;
    uint32_t      e_flags;
    uint16_t      e_ehsize;
    uint16_t      e_phentsize;
    uint16_t      e_phnum;
    uint16_t      e_shentsize;
    uint16_t      e_shnum;
    uint16_t      e_shstrndx;
}   t_elf64_header;


int mb_validate_elf64(int fd, t_elf64_header *header);
#endif
