#include "mt_libs.h"

int
mt_delline (void)
{
  write (STDOUT_FILENO, "\033[M", sizeof ("\033[M"));
  return 0;
}