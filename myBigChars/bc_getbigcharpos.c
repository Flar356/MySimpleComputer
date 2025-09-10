#include "bc_chars.h"
int
bc_getbigcharpos (int big[SIZE], int x, int y, int *value)
{
  if (value == NULL || big == NULL)
    {
      return -1;
    }

  *value = (big[y / sizeof (int)] >> (x + ((y % 4) * BYTE))) & 1;
  return 0;
}