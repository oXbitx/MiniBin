# include "../include/binary_reader.h"

int mb_file_open(const char* path)
{
  int fd;

  fd = open(path, O_RDONLY);
  if (fd == MB_ERROR) return (MB_ERROR);
  return (fd);
}

ssize_t mb_file_read(int fd, void *buffer, size_t count)
{
  ssize_t n;

  n = read(fd, buffer, count); 
  if (n == MB_ERROR) return (MB_ERROR);
  return (n);
}

off_t mb_file_size(int fd)
{
  struct stat statbuf;

  if (fstat(fd, &statbuf) == MB_ERROR) return (MB_ERROR);
  return (statbuf.st_size);
}

off_t mb_file_seek(int fd, off_t offset, int whence)
{
  off_t n;

  n = lseek(fd, offset, whence);
  if (n == MB_ERROR) return (MB_ERROR);
  return (n);
}

int mb_file_close(int fd)
{
  return (close(fd));
}
