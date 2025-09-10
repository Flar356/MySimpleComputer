#include <console.h>
#include <myReadKey.h>
#include <mySimpleComputer.h>

void
CPUINFO_ () // 0x01
{
  mt_gotoXY (75, 20);
  write (STDOUT_FILENO, "Никулин Максим Кириллович, ИС-242",
         sizeof ("Никулин Максим Кириллович, ИС-242"));
  for (int i = 1; i < 5; i++)
    {
      mt_gotoXY (75, 20 + i);
      write (STDOUT_FILENO, "                                 ",
             sizeof ("                                 "));
    }

  sleep (3);
  mt_gotoXY (75, 20);
  write (STDOUT_FILENO, "                                 ",
         sizeof ("                                 "));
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
}

void
READ_ (int oper) // 0x0A
{
  sc_regSet (E, 1);
  printTerm (oper, 1);
  rk_mytermregime (0, 1, 0, 0, 0);
  sc_regSet (E, 0);
}

void
WRITE_ (int oper) // 0x0B
{
  printTerm (oper, 0);
}

void
LOAD_ (int oper) // 0x14
{
  int value;
  sc_memoryGet (oper, &value);
  sc_accumulatorSet (value);
}

void
STORE_ (int oper) // 0x15
{
  int value;
  sc_accumulatorGet (&value);
  sc_memorySet (oper, value);
}

void
JUMP_ (int oper) // 0x28
{
  sc_icounterSet (oper);
}

void
JNEG_ (int oper) // 0x29
{
  int value;
  sc_accumulatorGet (&value);
  if ((value >> 14) > 0)
    {
      sc_icounterSet (oper);
    }
}

void
JZ_1FE (int oper) // 0x2A
{
  int value;
  sc_accumulatorGet (&value);
  if ((value & 0x3FFF) == 0)
    {
      sc_icounterSet (oper);
    }
}

void
HALT_ ()
{
  sc_regSet (T, 1);
}

void
CU ()
{
  int sign = 0;
  int operand = 0;
  int command = 0;
  int icounter = 0;
  int value = 0;

  sc_icounterGet (&icounter);

  if (sc_memoryGet (icounter, &value) == -1)
    {
      sc_regSet (M, 1);
      sc_regSet (T, 1);
      return;
    }
  if (sc_commandDecode (value, &sign, &command, &operand) == -1)
    {
      sc_regSet (E, 1);
      sc_regSet (T, 1);
      return;
    }
  if (sc_commandValidate (command) == -1 || sign == 1)
    {
      sc_regSet (E, 1);
      sc_regSet (T, 1);
      return;
    }
  switch (command)
    {
    case NOP:
      break;
    case CPUINFO:
      CPUINFO_ ();
      break;
    case READ:
      READ_ (operand);
      break;
    case WRITE:
      WRITE_ (operand);
      break;
    case LOAD:
      LOAD_ (operand);
      break;
    case STORE:
      STORE_ (operand);
      break;
    case JUMP:
      JUMP_ (operand);
      break;
    case JNEG:
      JNEG_ (operand);
      break;
    case JZ:
      JZ_1FE (operand);
      break;
    case HALT:
      HALT_ ();
      break;
    default:
      alu (value, operand);
      break;
    }
  int newcmd = 0;
  sc_icounterGet (&newcmd);
  if (newcmd == icounter)
    {
      if (sc_icounterSet (icounter + 1))
        {
          sc_regSet (T, 1);
        }
    }
}