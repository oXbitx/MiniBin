#ifndef MINIBIN_H
# define MINIBIN_H

# include <stddef.h>
# include <stdint.h>
# include <sys/types.h>

typedef enum e_mb_status
{
    MB_ERROR = -1,
    MB_FAIL = 0,
    MB_OK = 1
}   t_mb_status;

typedef enum e_mb_format
{
    MB_FORMAT_UNKNOWN = 0,
    MB_FORMAT_ELF,
    MB_FORMAT_PE
}   t_mb_format;

typedef struct s_mb_file
{
    int     fd;
    off_t   size;
    char    *path;
}   t_mb_file;

int     mb_file_open(t_mb_file *file, const char *path);
void    mb_file_close(t_mb_file *file);
int     mb_read_at(int fd, void *buffer, size_t size, uint64_t offset);
int     mb_detect_format(int fd, t_mb_format *format);
const char *mb_format_name(t_mb_format format);
int     mb_analyze_elf(int fd, uint64_t file_size, int verbose);
int     mb_analyze_pe(int fd, uint64_t file_size, int verbose);
int     mb_print_hex(int fd, uint64_t file_size, uint64_t offset, size_t length);
int     mb_print_strings(int fd, uint64_t file_size, size_t min_length);
int     mb_print_entropy(int fd, uint64_t file_size);
void    mb_print_usage(const char *program);

#endif
