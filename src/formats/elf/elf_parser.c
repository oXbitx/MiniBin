#include "minibin.h"
#include <elf.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *elf_type_name(uint16_t type)
{
    switch (type)
    {
        case ET_NONE: return ("None");
        case ET_REL: return ("Relocatable");
        case ET_EXEC: return ("Executable");
        case ET_DYN: return ("Shared object / PIE");
        case ET_CORE: return ("Core dump");
        default: return ("Processor-specific / unknown");
    }
}

static const char *machine_name(uint16_t machine)
{
    switch (machine)
    {
        case EM_386: return ("Intel 80386");
        case EM_X86_64: return ("AMD x86-64");
        case EM_ARM: return ("ARM");
        case EM_AARCH64: return ("AArch64");
        case EM_MIPS: return ("MIPS");
        default: return ("Unknown");
    }
}

static int analyze_elf32(int fd, uint64_t size, int verbose)
{
    Elf32_Ehdr h;
    if (size < sizeof(h) || mb_read_at(fd, &h, sizeof(h), 0) != MB_OK)
        return (MB_FAIL);
    if (h.e_ident[EI_DATA] != ELFDATA2LSB)
    {
        printf("ELF32 big-endian files are detected but not yet parsed.\n");
        return (MB_FAIL);
    }
    printf("Class: ELF32\nType: %s (%u)\nMachine: %s (%u)\n",
        elf_type_name(h.e_type), h.e_type, machine_name(h.e_machine), h.e_machine);
    printf("Entry point: 0x%08" PRIx32 "\n", h.e_entry);
    printf("Program headers: %u at offset 0x%x\n", h.e_phnum, h.e_phoff);
    printf("Section headers: %u at offset 0x%x\n", h.e_shnum, h.e_shoff);
    if (verbose)
        printf("Header size: %u bytes; file size: %" PRIu64 " bytes\n", h.e_ehsize, size);
    if (h.e_ehsize != sizeof(h))
        printf("Warning: unexpected ELF32 header size.\n");
    return (MB_OK);
}

static int analyze_elf64(int fd, uint64_t size, int verbose)
{
    Elf64_Ehdr h;
    uint64_t table_size;

    if (size < sizeof(h) || mb_read_at(fd, &h, sizeof(h), 0) != MB_OK)
        return (MB_FAIL);
    if (h.e_ident[EI_DATA] != ELFDATA2LSB)
    {
        printf("ELF64 big-endian files are detected but not yet parsed.\n");
        return (MB_FAIL);
    }
    if (h.e_ehsize != sizeof(h))
        printf("Warning: ELF header size is %u; expected %zu.\n", h.e_ehsize, sizeof(h));
    printf("Class: ELF64\nType: %s (%u)\nMachine: %s (%u)\n",
        elf_type_name(h.e_type), h.e_type, machine_name(h.e_machine), h.e_machine);
    printf("Entry point: 0x%016" PRIx64 "\n", h.e_entry);
    printf("Program headers: %u at offset 0x%" PRIx64 "\n", h.e_phnum, h.e_phoff);
    printf("Section headers: %u at offset 0x%" PRIx64 "\n", h.e_shnum, h.e_shoff);
    if (verbose)
        printf("Header size: %u bytes; file size: %" PRIu64 " bytes\n", h.e_ehsize, size);

    if (h.e_phnum && h.e_phnum != PN_XNUM)
    {
        if (h.e_phentsize < sizeof(Elf64_Phdr)
            || h.e_phoff > size
            || (uint64_t)h.e_phnum > (size - h.e_phoff) / h.e_phentsize)
            printf("Warning: program header table is outside file bounds or malformed.\n");
        else
        {
            table_size = (uint64_t)h.e_phnum * h.e_phentsize;
            if (verbose)
                printf("Program header table size: %" PRIu64 " bytes\n", table_size);
            printf("\nProgram Headers:\n");
            for (uint16_t i = 0; i < h.e_phnum; ++i)
            {
                Elf64_Phdr p;
                uint64_t off = h.e_phoff + (uint64_t)i * h.e_phentsize;
                if (mb_read_at(fd, &p, sizeof(p), off) != MB_OK)
                    break;
                printf("  [%u] type=0x%x flags=0x%x offset=0x%" PRIx64
                    " vaddr=0x%" PRIx64 " filesz=0x%" PRIx64
                    " memsz=0x%" PRIx64 " align=0x%" PRIx64 "\n",
                    i, p.p_type, p.p_flags, p.p_offset, p.p_vaddr,
                    p.p_filesz, p.p_memsz, p.p_align);
            }
        }
    }
    return (MB_OK);
}

int mb_analyze_elf(int fd, uint64_t file_size, int verbose)
{
    unsigned char ident[EI_NIDENT];

    if (file_size < EI_NIDENT || mb_read_at(fd, ident, sizeof(ident), 0) != MB_OK)
        return (MB_FAIL);
    if (ident[EI_CLASS] == ELFCLASS32)
        return (analyze_elf32(fd, file_size, verbose));
    if (ident[EI_CLASS] == ELFCLASS64)
        return (analyze_elf64(fd, file_size, verbose));
    printf("Invalid or unsupported ELF class: %u\n", ident[EI_CLASS]);
    return (MB_FAIL);
}
