#include "mt_libs.h"
int
mt_getscreensize (int *rows, int *cols)
{
  struct winsize termszie;
  if (!(ioctl (STDOUT_FILENO, TIOCGWINSZ, &termszie)))
    {
      *rows = termszie.ws_row;
      *cols = termszie.ws_col;
      return 0;
    }
  else
    {
      return -1;
    }
}