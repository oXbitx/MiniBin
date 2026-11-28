#define _POSIX_C_SOURCE 200809L
#include "minibin.h"
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

int mb_file_open(t_mb_file *file, const char *path)
{
    struct stat st;

    if (!file || !path)
        return (MB_ERROR);
    memset(file, 0, sizeof(*file));
    file->fd = -1;
    file->fd = open(path, O_RDONLY);
    if (file->fd < 0)
        return (MB_ERROR);
    if (fstat(file->fd, &st) < 0 || !S_ISREG(st.st_mode) || st.st_size < 0)
    {
        close(file->fd);
        file->fd = -1;
        return (MB_ERROR);
    }
    file->path = strdup(path);
    if (!file->path)
    {
        close(file->fd);
        file->fd = -1;
        return (MB_ERROR);
    }
    file->size = st.st_size;
    return (MB_OK);
}

void mb_file_close(t_mb_file *file)
{
    if (!file)
        return;
    if (file->fd >= 0)
        close(file->fd);
    free(file->path);
    file->path = NULL;
    file->fd = -1;
    file->size = 0;
}

int mb_read_at(int fd, void *buffer, size_t size, uint64_t offset)
{
    size_t done = 0;
    ssize_t n;

    if (fd < 0 || (!buffer && size != 0) || offset > (uint64_t)INT64_MAX)
        return (MB_ERROR);
    while (done < size)
    {
        n = pread(fd, (char *)buffer + done, size - done,
                (off_t)(offset + done));
        if (n < 0 && errno == EINTR)
            continue;
        if (n <= 0)
            return (MB_ERROR);
        done += (size_t)n;
    }
    return (MB_OK);
}
