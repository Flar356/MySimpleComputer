#include "rk_enums.h"

int
rk_mytermrestore ()
{
  struct termios term;
  FILE *file = fopen ("term.bin", "rb");

  if (file == NULL || fread (&term, sizeof (term), 1, file) <= 0)
    {
      return -1;
    }

  fclose (file);
  tcsetattr (STDIN_FILENO, TCSAFLUSH, &term);

  return 0;
}
