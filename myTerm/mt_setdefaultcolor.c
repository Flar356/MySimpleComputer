#include "mt_libs.h"

int
mt_setdefaultcolor (void)
{
  write (STDOUT_FILENO, "\033[0;0m", sizeof ("\033[0;0m"));
  return 0;
}