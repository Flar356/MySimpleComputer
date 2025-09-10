#include "mt_libs.h"

int
mt_setbgcolor (enum Colors color)
{
  char bg[30] = { 0 };
  sprintf (bg, "\033[%dm", color);
  write (STDOUT_FILENO, bg, strlen (bg));
  return 0;
}