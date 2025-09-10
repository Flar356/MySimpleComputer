#pragma once
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>
enum Colors
{
  FBlack = 30,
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
int mt_getscreensize (int *rows, int *cols);