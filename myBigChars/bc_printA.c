#include "bc_chars.h"

int
bc_printA (char *str)
{
  char buf[8];
  sprintf (buf, "\E(0%s\E(B", str);
  write (STDOUT_FILENO, buf, strlen (buf));
  return 0;
}