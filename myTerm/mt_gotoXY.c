#include "mt_libs.h"

int
mt_gotoXY (int a, int b)
{
  int rows, cols;
  mt_getscreensize (&rows, &cols);

  char go[40];
  sprintf (go, "\033[%d;%dH", b, a);
  write (STDOUT_FILENO, go, strlen (go));
  return 0;
}