#include "sc_variables.h"
int
sc_memoryLoad (const char *filename)
{
  FILE *fp = fopen (filename, "rb");
  if (!fp)
    {
      return -1;
    }

  fread (RAM, sizeof (int), SIZERAM, fp);

  fclose (fp);

  return 0;
}