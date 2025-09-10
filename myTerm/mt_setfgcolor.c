#include "mt_libs.h"

int
mt_setfgcolor (enum Colors color)
{
  char fg[30];
  sprintf (fg, "\033[%dm", color);
  write (STDOUT_FILENO, fg, strlen (fg));
  return 0;
}