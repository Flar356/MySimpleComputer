#pragma once
#include <fcntl.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>
enum Colors
{
  Fblack = 30,
  Fred,
  Fgreen,
  Fyellow,
  Fblue,
  Fmagenta,
  Fcyan,
  Fgray,
  Fdef = 39,

  Bblack = 40,
  Bred,
  Bgreen,
  Byellow,
  Bblue,
  Bmagenta,
  Bcyan,
  Bgray,
  Bdef = 49
};
int mt_clrscr (void);
int mt_gotoXY (int a, int b);
int mt_getscreensize (int *rows, int *cols);
int mt_setbgcolor (enum Colors color);
int mt_setfgcolor (enum Colors color);
int mt_delline (void);
int mt_setdefaultcolor (void);
int mt_setcursorvisible (int value);