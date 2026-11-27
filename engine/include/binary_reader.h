#ifndef BINARY_READER_H
# define BINARY_READER_H

# define MB_EOF 0
# define MB_Error -1

#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

int mb_file_open(const char* path);
ssize_t mb_file_read(int fd, void *buffer, size_t count);
off_t mb_file_size(int fd);

#endif
