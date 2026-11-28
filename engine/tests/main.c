#include "main.h"


#include "../include/elf_parser.h"
#include "../include/detector.h"
#include "../include/binary_reader.h"



int main(int ac, char **av)
{
    int fd;
    int result;
    t_elf64_header header;

    if (ac != 2)
    {
        printf("Usage: %s <binary_file>\n", av[0]);
        return (1);
    }

    /* Open file */
    fd = mb_file_open(av[1]);
    if (fd == MB_ERROR)
    {
        perror("Error opening file");
        return (1);
    }

    printf("File: %s\n", av[1]);

    /* Detect ELF signature */
    result = mb_is_elf(fd);
    if (result == MB_ERROR)
    {
        printf("Error reading file signature\n");
        mb_file_close(fd);
        return (1);
    }
    if (result != MB_SUCCESS)
    {
        printf("Not an ELF file\n");
        mb_file_close(fd);
        return (1);
    }

    printf("ELF signature detected!\n");

    /* Validate ELF64 header */
    result = mb_validate_elf64(fd, &header);
    if (result == MB_ERROR)
        printf("Error reading ELF header\n");
    else if (result == MB_FAILD)
        printf("Invalid or unsupported ELF64 header\n");
    else
    {
        printf("ELF64 header validated successfully!\n");

        printf("Type: %u\n", header.e_type);
        printf("Machine: %u\n", header.e_machine);
        printf("Version: %u\n", header.e_version);
        printf("Entry point: 0x%lx\n",
            (unsigned long)header.e_entry);
        printf("Program header offset: %lu\n",
            (unsigned long)header.e_phoff);
        printf("Section header offset: %lu\n",
            (unsigned long)header.e_shoff);
        printf("Header size: %u\n", header.e_ehsize);
        printf("Program headers: %u\n", header.e_phnum);
        printf("Section headers: %u\n", header.e_shnum);
    }

    /* Close file */
    if (mb_file_close(fd) == MB_ERROR)
    {
        perror("Error closing file");
        return (1);
    }

    printf("File closed successfully\n");
    return (result == MB_SUCCESS ? 0 : 1);
}

