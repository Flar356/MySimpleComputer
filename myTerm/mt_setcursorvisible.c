#include "mt_libs.h"

int
mt_setcursorvisible (int value)
{
  if (value)
    {
      write (STDOUT_FILENO, "\033[?12;25h", sizeof ("\033[?12;25h"));
    }
  else
    {
      write (STDOUT_FILENO, "\033[?25l", sizeof ("\033[?25l"));
    }
  return 0;
}
