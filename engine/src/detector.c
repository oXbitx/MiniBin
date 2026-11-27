#include "../include/detector.h"
#include "../include/binary_reader.h"
#include <stdio.h>

int mb_is_elf(int fd)
{
  unsigned char buffer[4];
  unsigned char magic[4] = {0x7f, 0x45, 0x4c, 0x46};

  if (mb_file_seek(fd, 0, SEEK_SET) == MB_ERROR)
    return (MB_ERROR);
  if (mb_file_read(fd, buffer, 4) == MB_ERROR)
    return (MB_ERROR);
  for (int i = 0; i < 4; i++)
  {
    if (buffer[i] != magic[i])
      return (MB_FAILD);
  }
  return (MB_SUCCESS);
}
