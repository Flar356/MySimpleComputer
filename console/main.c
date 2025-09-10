#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <unistd.h>

#include "myBigChars.h"
#include "myReadKey.h"
#include "mySimpleComputer.h"
#include <console.h>

#define INPUTCELL 0
#define INPUTACCUM 1
#define INPUTICOUNTER 2

void
loadFont (int *bigchar, int n)
{
  FILE *f = fopen ("font.bin", "rb");

  if (f == NULL)
    {
      printf ("Cant open file with font\n");
      exit (EXIT_FAILURE);
    }

  fread (bigchar, sizeof (int), n * ARR_SIZE, f);
  fclose (f);
}

void
InitMem ()
{
  sc_memoryInit ();
  for (int i = 0; i < rand () % SIZERAM; ++i)
    {
      sc_memorySet (i, rand () % 0x7fff);
    }

  sc_regInit ();
  sc_accumulatorInit ();
  sc_icounterInit ();
}

int
CheckOutputStream ()
{
  int rows = 0;
  int cols = 0;

  if (!ttyname (STDOUT_FILENO))
    {
      printf ("Output stream is not a terminal\n");
      return 0;
    }

  mt_getscreensize (&rows, &cols);

  mt_clrscr ();
  if (!(90 < cols && 26 < rows))
    {
      printf ("Small terminal size\n");
      return 0;
    }
  return 1;
}

void
Init (int *bigchar)
{
  loadFont (bigchar, 18);
  int status = CheckOutputStream ();
  if (!status)
    {
      exit (EXIT_FAILURE);
    }

  InitMem ();
}

void
printMem (int addresOfcellnum)
{
  for (int i = 0; i < SIZERAM; ++i)
    {
      printCell (i, Fdef, Bdef);
    }
  printCell (addresOfcellnum, Fblack, Bgray);
}

void
UpdateAll (int bigchars[][ARR_SIZE], int addresOfcellnum)
{
  printMem (addresOfcellnum);
  printFlags ();
  printDecodedCommand (addresOfcellnum);
  printAccumulator ();
  printCounters ();
  printCommand ();
  printBigCell (addresOfcellnum, bigchars);
  // printTerm(0, 0);
}

void
InPlaceInput (int line, int colmn, int type)
{
  int value = -1;

  mt_setcursorvisible (1);

  mt_gotoXY (colmn, line);
  write (STDOUT_FILENO, "     ", 5);
  mt_gotoXY (colmn, line);

  rk_readvalue (&value, 10);

  if (value == -1)
    {
      mt_setcursorvisible (0);
      return;
    }

  if (type == INPUTCELL)
    {
      sc_memorySet (((line - 2) * 10 + (colmn - 2) / 6), value);
    }
  else if (type == INPUTACCUM)
    {
      sc_accumulatorSet (value);
    }
  else if (type == INPUTICOUNTER)
    {
      sc_icounterSet (value);
    }

  mt_setcursorvisible (0);
}

void
MemorySave ()
{
  char buf[128] = { 0 };

  mt_gotoXY (1, 26);
  write (STDOUT_FILENO, "Введите имя файла для сохранения: ", 63);

  mt_setcursorvisible (1);
  rk_mytermsave ();

  rk_mytermregime (1, 1, 1, 1, 0);

  read (STDIN_FILENO, buf, 127);
  buf[bc_strlen (buf) - 1] = '\0';

  sc_memorySave (buf);

  rk_mytermrestore ();
  mt_setcursorvisible (0);

  mt_gotoXY (1, 26);
  mt_delline ();
}

void
MemoryLoad ()
{
  char buf[128] = { 0 };

  mt_gotoXY (1, 26);
  write (STDOUT_FILENO, "Введите имя файла для загрузки: ", 59);

  mt_setcursorvisible (1);
  rk_mytermsave ();

  rk_mytermregime (1, 1, 1, 1, 0);

  read (STDIN_FILENO, buf, 127);
  buf[bc_strlen (buf) - 1] = '\0';

  sc_memoryLoad (buf);

  rk_mytermrestore ();
  mt_setcursorvisible (0);

  mt_gotoXY (1, 26);
  mt_delline ();
}

void
MemoryReset ()
{
  sc_memoryInit ();
}

int
main ()
{
  int bigchars[18][2];
  int cellnum = 0;
  int esc = 1;
  Init (*bigchars);

  mt_setcursorvisible (0);

  bc_box (1, 1, 61, 15, Fdef, Bdef, " Оперативная память ", Fred, Bdef);
  bc_box (1, 16, 61, 18, Fdef, Bdef, " Редактируемая ячейка (декодированно) ",
          Fred, Bdef);
  bc_box (62, 1, 87, 3, Fdef, Bdef, " Аккумулятор ", Fred, Bdef);
  bc_box (62, 4, 87, 6, Fdef, Bdef, " Счётчик инструкций ", Fred, Bdef);
  bc_box (88, 4, 111, 6, Fdef, Bdef, " Команда ", Fred, Bdef);
  bc_box (88, 1, 111, 3, Fdef, Bdef, " Флаги ", Fred, Bdef);
  bc_box (62, 7, 111, 18, Fdef, Bdef, " Редактируемая ечейка (увеличено) ",
          Fred, Bdef);
  bc_box (63, 19, 73, 25, Fdef, Bdef, " IN--OUT ", Fred, Bgray);
  bc_box (1, 19, 62, 25, Fdef, Bdef, " Кеш Память ", Fred, Bdef);
  bc_box (74, 19, 111, 25, Fdef, Bdef, " Клавиатура ", Fred, Bdef);
  mt_gotoXY (75, 20);
  write (STDOUT_FILENO, "l - load  s - save i - reset", 29);
  mt_gotoXY (75, 21);
  write (STDOUT_FILENO, "r - run  t - step", 18);
  mt_gotoXY (75, 22);
  write (STDOUT_FILENO, "ESC - выход", 17);
  mt_gotoXY (75, 23);
  write (STDOUT_FILENO, "F5 - accumulator", 17);
  mt_gotoXY (75, 24);
  write (STDOUT_FILENO, "F6 - instruction counter", 25);

  signal (SIGALRM, IRC);
  signal (SIGUSR1, IRC);

  struct itimerval nval, oval;

  nval.it_interval.tv_sec = 0;
  nval.it_interval.tv_usec = 500000;
  nval.it_value.tv_sec = 1;
  nval.it_value.tv_usec = 0;

  setitimer (ITIMER_REAL, &nval, &oval);
  rk_mytermregime (0, 1, 1, 0, 0);
  UpdateAll (bigchars, cellnum);
  int interrupt = 0;
  while (esc)
    {
      enum keys key = -1;
      interrupt = 0;

      sc_regGet (T, &interrupt);

      if (interrupt == 1)
        {
          rk_readkey (&key);
        }

      switch (key)
        {
        case ESC:
          esc = 0;
          break;
        case LEFT:
          if (cellnum == 120)
            {
              cellnum += 7;
            }
          else if (cellnum % 10 == 0)
            cellnum += 9;
          else
            cellnum -= 1;
          break;
        case RIGHT:
          if (cellnum == 127)
            {
              cellnum -= 7;
            }
          else if (cellnum % 10 == 9)
            cellnum -= 9;
          else
            cellnum += 1;
          break;
        case UP:
          if (cellnum == 8 || cellnum == 9)
            {
              cellnum += 110;
            }
          else if (cellnum < 10)
            cellnum += 120;
          else
            cellnum -= 10;
          break;
        case DOWN:
          if (cellnum == 118 || cellnum == 119)
            {
              cellnum -= 110;
            }
          else if (cellnum > 119)
            cellnum -= 120;
          else
            cellnum += 10;
          break;
        case ENTER:
          InPlaceInput (cellnum / 10 + 2, (cellnum % 10) * 6 + 2, INPUTCELL);
          break;
        case F5:
          InPlaceInput (2, 69, INPUTACCUM);
          break;
        case F6:
          InPlaceInput (5, 69, INPUTICOUNTER);
          break;
        case L:
          MemoryLoad ();
          break;
        case S:
          MemorySave ();
          break;
        case I:
          MemoryReset ();
          sc_accumulatorInit ();
          sc_icounterInit ();
          sc_regInit ();
          break;
        case R:
          sc_regSet (T, 0);
          key = -1;
          break;
        case t:
          CU ();
          break;
        default:
          break;
        }

      UpdateAll (bigchars, cellnum);
    }

  rk_mytermregime (1, 1, 1, 1, 0);
  mt_setcursorvisible (1);
  mt_clrscr ();
  mt_gotoXY (1, 1);

  return 0;
}
