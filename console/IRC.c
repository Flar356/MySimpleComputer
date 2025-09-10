#include <mySimpleComputer.h>
#include <signal.h>
#include <unistd.h>

#include <console.h>

void
IRC (int signum)
{
  int flag;
  if (signum == SIGUSR1)
    {
      sc_memoryInit ();
      sc_regInit ();
      sc_accumulatorInit ();
      sc_icounterSet (0);
      sc_regSet (T, 1);
    }
  if (signum == SIGALRM)
    {
      sc_regGet (T, &flag);
    }
  if (flag)
    return;
  CU ();
}