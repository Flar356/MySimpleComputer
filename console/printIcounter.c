#include <mySimpleComputer.h>
#include <myTerm.h>
void
printIcounter (void)
{
  int value = 0;
  int sign;
  int command;
  int operand;
  sc_icounterGet (&value);
  sc_commandDecode (value, &sign, &command, &operand);
  int len;
  char buf[100] = { 0 };

  bc_box (62, 4, 84, 6, Fdef, Bdef, " Счетчик команд ", Fred, Bdef);

  if (sign == 0)
    {
      len = sprintf (buf, "T:        IC: +%.2x%.2x", command, operand);
    }
  else
    {
      len = sprintf (buf, "T:        IC: -%.2x%.2x", command, operand);
    }
  mt_gotoXY (63, 5);
  write (STDOUT_FILENO, buf, len);
}
