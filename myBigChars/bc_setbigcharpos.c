#include "bc_chars.h"

int
bc_setbigcharpos (int big[SIZE], int x, int y, int value)
{
  if (big == NULL)
    {
      return -1;
    }

  if (value == 0)
    {
      big[y / 4] = big[y / 4] & ~(1 << (x + ((y % 4) * BYTE)));
    }
  else
    {
      big[y / 4] = big[y / 4] | (1 << (x + ((y % 4) * BYTE)));
    }
  return 0;
}