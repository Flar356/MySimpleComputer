#include <mySimpleComputer.h>
void
printFlags (void)
{
  char str[5] = "POMET";
  int flag = 1;
  // bc_box (86, 1, 107, 3, Fdef, Bdef, " Регистр флагов ", Fred, Bdef);
  mt_gotoXY (95, 2);
  for (int i = 0; i < 5; i++)
    {
      int value = 1;
      sc_regGet (flag, &value);
      if (value == 0)
        {
          write (STDOUT_FILENO, "_ ", sizeof ("_ "));
        }
      else
        {
          char tmp = str[i];
          write (STDOUT_FILENO, &tmp, sizeof (str[i]));
          write (STDOUT_FILENO, " ", sizeof (" "));
        }
      flag = flag * 2;
    }
}