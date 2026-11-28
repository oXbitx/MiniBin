
#include "../include/elf_parser.h"
#include "../include/binary_reader.h"

#include <elf.h>
#include <stdio.h>
#include <sys/types.h>

/* Read ELF64 header */

static int mb_parse_elf64(int fd, t_elf64_header *header)
{
    ssize_t bytes_read;

    if (mb_file_seek(fd, 0, SEEK_SET) == MB_ERROR)
        return (MB_ERROR);
    bytes_read = mb_file_read(fd, header, sizeof(*header));
    if (bytes_read != (ssize_t)sizeof(*header))
        return (MB_ERROR);
    return (MB_SUCCESS);
}

/* Check ELF identification */

static int mb_check_elf_class(unsigned char *buffer)
{
    if (buffer[EI_CLASS] == ELFCLASS64)
        return (MB_SUCCESS);
    return (MB_FAILD);
}

static int mb_check_endianness(unsigned char *buffer)
{
    if (buffer[EI_DATA] == ELFDATA2LSB)
        return (MB_SUCCESS);
    return (MB_FAILD);
}

static int mb_check_elf_ident_version(unsigned char *buffer)
{
    if (buffer[EI_VERSION] == EV_CURRENT)
        return (MB_SUCCESS);
    return (MB_FAILD);
}

/* Check ELF header fields */

static int mb_check_elf_type(t_elf64_header *header)
{
    if (header->e_type == ET_NONE
        || header->e_type == ET_REL
        || header->e_type == ET_EXEC
        || header->e_type == ET_DYN
        || header->e_type == ET_CORE)
        return (MB_SUCCESS);
    return (MB_FAILD);
}

static int mb_check_elf_machine(t_elf64_header *header)
{
    if (header->e_machine == EM_X86_64)
        return (MB_SUCCESS);
    return (MB_FAILD);
}

static int mb_check_elf_version(t_elf64_header *header)
{
    if (header->e_version == EV_CURRENT)
        return (MB_SUCCESS);
    return (MB_FAILD);
}

static int mb_check_elf_header_size(t_elf64_header *header)
{
    if (header->e_ehsize == sizeof(t_elf64_header))
        return (MB_SUCCESS);
    return (MB_FAILD);
}

/* Check program header table */

static int mb_check_elf_program_headers(t_elf64_header *header)
{
    if (header->e_phnum == PN_XNUM)
        return (MB_FAILD);

    if (header->e_phnum > 0)
    {
        if (header->e_phoff == 0)
            return (MB_FAILD);
        if (header->e_phentsize != sizeof(Elf64_Phdr))
            return (MB_FAILD);
    }
    return (MB_SUCCESS);
}

/* Check section header table */

static int mb_check_elf_section_headers(t_elf64_header *header)
{
    if (header->e_shoff == 0)
    {
        if (header->e_shnum != 0)
            return (MB_FAILD);
        return (MB_SUCCESS);
    }

    if (header->e_shentsize != sizeof(Elf64_Shdr))
        return (MB_FAILD);

    return (MB_SUCCESS);
}

/* Validate complete ELF64 header */

int mb_validate_elf64(int fd, t_elf64_header *header)
{
    if (header == NULL)
        return (MB_ERROR);

    if (mb_parse_elf64(fd, header) == MB_ERROR)
        return (MB_ERROR);

    if (mb_check_elf_class(header->e_ident) != MB_SUCCESS)
        return (MB_FAILD);

    if (mb_check_endianness(header->e_ident) != MB_SUCCESS)
        return (MB_FAILD);

    if (mb_check_elf_ident_version(header->e_ident) != MB_SUCCESS)
        return (MB_FAILD);

    if (mb_check_elf_type(header) != MB_SUCCESS)
        return (MB_FAILD);

    if (mb_check_elf_machine(header) != MB_SUCCESS)
        return (MB_FAILD);

    if (mb_check_elf_version(header) != MB_SUCCESS)
        return (MB_FAILD);

    if (mb_check_elf_header_size(header) != MB_SUCCESS)
        return (MB_FAILD);

    if (mb_check_elf_program_headers(header) != MB_SUCCESS)
        return (MB_FAILD);

    if (mb_check_elf_section_headers(header) != MB_SUCCESS)
        return (MB_FAILD);

    return (MB_SUCCESS);
}

