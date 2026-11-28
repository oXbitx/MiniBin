#include "minibin.h"
#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void mb_print_usage(const char *program)
{
    printf("Usage: %s [OPTION] FILE\n", program);
    printf("  -i, --info       Detect format and display headers\n");
    printf("  -x, --hex        Display first 256 bytes in hex\n");
    printf("  -s, --strings    Extract printable ASCII strings (min 4)\n");
    printf("  -e, --entropy    Calculate Shannon entropy\n");
    printf("  -a, --all        Run all available analyses\n");
    printf("  -h, --help       Show this help\n");
}

int main(int argc, char **argv)
{
    t_mb_file file;
    t_mb_format format;
    const char *option, *path;
    int status = MB_OK, verbose = 1;

    if (argc == 2 && (!strcmp(argv[1], "-h") || !strcmp(argv[1], "--help")))
    {
        mb_print_usage(argv[0]);
        return (0);
    }
    if (argc != 3)
    {
        mb_print_usage(argv[0]);
        return (1);
    }
    option = argv[1];
    path = argv[2];
    if (mb_file_open(&file, path) != MB_OK)
    {
        fprintf(stderr, "minibin: cannot open '%s': %s\n", path, strerror(errno));
        return (1);
    }
    printf("File: %s\nSize: %jd bytes\n", path, (intmax_t)file.size);
    if (!strcmp(option, "-i") || !strcmp(option, "--info") || !strcmp(option, "-a") || !strcmp(option, "--all"))
    {
        if (mb_detect_format(file.fd, &format) != MB_OK)
            status = MB_FAIL;
        else
        {
            printf("Format: %s\n", mb_format_name(format));
            if (format == MB_FORMAT_ELF)
                status = mb_analyze_elf(file.fd, (uint64_t)file.size, verbose);
            else if (format == MB_FORMAT_PE)
                status = mb_analyze_pe(file.fd, (uint64_t)file.size, verbose);
            else
                printf("No parser available for this format.\n");
        }
    }
    if (!strcmp(option, "-x") || !strcmp(option, "--hex") || !strcmp(option, "-a") || !strcmp(option, "--all"))
        status = mb_print_hex(file.fd, (uint64_t)file.size, 0, 256);
    if (!strcmp(option, "-s") || !strcmp(option, "--strings") || !strcmp(option, "-a") || !strcmp(option, "--all"))
        status = mb_print_strings(file.fd, (uint64_t)file.size, 4);
    if (!strcmp(option, "-e") || !strcmp(option, "--entropy") || !strcmp(option, "-a") || !strcmp(option, "--all"))
        status = mb_print_entropy(file.fd, (uint64_t)file.size);
    if (strcmp(option, "-i") && strcmp(option, "--info")
        && strcmp(option, "-x") && strcmp(option, "--hex")
        && strcmp(option, "-s") && strcmp(option, "--strings")
        && strcmp(option, "-e") && strcmp(option, "--entropy")
        && strcmp(option, "-a") && strcmp(option, "--all"))
    {
        fprintf(stderr, "Unknown option: %s\n", option);
        mb_print_usage(argv[0]);
        status = MB_FAIL;
    }
    mb_file_close(&file);
    return (status == MB_OK ? 0 : 1);
}
