#include <math.h>
#include <mySimpleComputer.h>
#include <myTerm.h>

void
printDecodedCommand (int value)
{
  char buffer[256];
  int length = 0;
  length += sprintf (buffer + length,
                     "dec: %.5d | oct: %.6o | hex: %.4X  bin: ", value, value,
                     value);

  for (int i = 15; i >= 0; i--)
    {
      buffer[length++] = ((value >> i) & 1) ? '1' : '0';
    }
  buffer[length++] = '\n';
  buffer[length] = '\0';
  mt_gotoXY (2, 17);
  write (STDOUT_FILENO, buffer, length);
  bc_box (1, 16, 61, 18, Fdef, Bdef, "Редактируемая ячейка (формат)", Fred,
          Bgray);
}