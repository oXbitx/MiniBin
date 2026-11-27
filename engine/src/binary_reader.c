# include "../include/binary_reader.h"
#include <stdio.h>

int mb_file_open(const char* path)
{
  int fd;

  fd = open(path, O_RDONLY);
  if (fd == MB_Error)
    return (MB_Error);
  return (fd);
}

ssize_t mb_file_read(int fd, void *buffer, size_t count)
{
  ssize_t n;

  n = read(fd, buffer, count); 
  if (n == MB_Error)
    return (MB_Error);
  return (n);
}

off_t mb_file_size(int fd)
{

}














int main(void)
{
  char buff[16];

  int fd = mb_file_open("hello");
  mb_file_read(fd, buff, 16);
  
  for (int i = 0; i < 16; i++)
    printf("%2x ",(unsigned char)buff[i]);
  return 0;
}
