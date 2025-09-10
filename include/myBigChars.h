#pragma once
#include <stdio.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

#include "myTerm.h"

#define BITS_IN_BYTE 8
#define ARR_SIZE 2

int bc_printA (char *str);
int bc_box (int x1, int y1, int x2, int y2, enum Colors box_fg,
            enum Colors box_bg, char *header, enum Colors header_fg,
            enum Colors header_bg);
int bc_bigcharread (int fd, int *big, int need_count, int *count);
int bc_bigcharwrite (int fd, int *big, int count);
int bc_getbigcharpos (int big[ARR_SIZE], int x, int y, int *value);
int bc_printbigchar (int *big, int x, int y, enum Colors fg, enum Colors bg);
int bc_setbigcharpos (int big[ARR_SIZE], int x, int y, int value);
int bc_strlen (char *str);