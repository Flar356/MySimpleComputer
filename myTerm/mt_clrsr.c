#include "mt_libs.h"

int
mt_clrscr (void)
{
  write (STDOUT_FILENO, "\E[H\E[2J", sizeof ("\E[H\E[2J"));
  return 0;
}