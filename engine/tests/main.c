#include "../include/binary_reader.h"
#include "../include/detector.h"
#include <stdio.h>

int main(int ac, char **av)
{
    (void)ac;
    char buff[16];
    int fd;
    ssize_t n;
    off_t size;

    fd = mb_file_open(av[1]);
    if (fd == -1)
    {
        printf("ERROR: opening file\n");
        return (1);
    }
    printf("1. File opened successfully\n");

    size = mb_file_size(fd);
    if (size == -1)
    {
        printf("ERROR: getting file size\n");
        mb_file_close(fd);
        return (1);
    }
    printf("2. File size: %ld bytes\n", (long)size);

    if (mb_file_seek(fd, 0, SEEK_SET) == -1)
    {
        printf("ERROR: seeking file\n");
        mb_file_close(fd);
        return (1);
    }
    printf("3. Seek successful\n");

    n = mb_file_read(fd, buff, sizeof(buff));
    if (n == -1)
    {
        printf("ERROR: reading file\n");
        mb_file_close(fd);
        return (1);
    }
    printf("4. Bytes read: %ld\n", (long)n);

    for (int i = 0; i < n; i++)
        printf("%02x ", (unsigned char)buff[i]);
    printf("\n");
    
    if (mb_is_elf(fd))
      printf("File type: ELF\n");

    if (mb_file_close(fd) == -1)
        return (1);

    printf("5. File closed successfully\n");

    return (0);
}
