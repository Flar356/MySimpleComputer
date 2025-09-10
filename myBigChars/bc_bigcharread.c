
#include "bc_chars.h"

int
bc_bigcharread (int fd, int *big, int need_count, int *count)
{
  if (big == NULL || count == NULL)
    {
      return -1;
    }

  *count = read (fd, big, need_count * sizeof (int) * SIZE)
           / (sizeof (int) * SIZE);
  return 0;
}