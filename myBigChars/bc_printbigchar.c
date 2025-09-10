#include "../include/myTerm.h"

#include "bc_chars.h"
#include <stdio.h>

int
bc_printbigchar (int bigchar[SIZE], int x, int y, enum Colors fg,
                 enum Colors bg)
{
  int rows = 0;
  int cols = 0;

  mt_getscreensize (&rows, &cols);

  if (x + BYTE > cols || y + BYTE > rows || bigchar == NULL)
    {
      return -1;
    }

  mt_gotoXY (x, y);
  mt_setbgcolor (bg);
  mt_setfgcolor (fg);

  for (int i = 0; i < SIZE * sizeof (int); i++)
    {
      for (int j = 0; j < BYTE; j++)
        {
          int flag = 0;
          bc_getbigcharpos (bigchar, j, i, &flag);

          if (flag == 1)
            {
              mt_gotoXY (x + j, y + i);
              bc_printA (BOXCHAR_REC);
            }
          else
            {
              mt_gotoXY (x + j, y + i);
              bc_printA (" ");
            }
        }
    }
  mt_setdefaultcolor ();
  return 0;
}