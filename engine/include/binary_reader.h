#ifndef BINARY_READER_H
# define BINARY_READER_H

# define MB_EOF 0
# define MB_ERROR -1

#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

int mb_file_open(const char* path);
ssize_t mb_file_read(int fd, void *buffer, size_t count);
off_t mb_file_size(int fd);
off_t mb_file_seek(int fd, off_t offset, int whence);
int mb_file_close(int fd);

#endif
