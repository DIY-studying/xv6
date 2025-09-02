#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
  int i;

  for (i = 1; i < argc; i++)
  {
    char *p = argv[i];
    while (*p != 0)
    {
      if (*p == '\\' && *(p + 1) == 'n')
      {
        *p = '\n';
        while (1)
        {
          p++;
          if (*p == 0)
            break;
          *(p) = *(p + 1);
        }
        break;
      }
      p++;
    }

    write(1, argv[i], strlen(argv[i]));
    if (i + 1 < argc)
    {
      write(1, " ", 1);
    }
    else
    {
      write(1, "\n", 1);
    }
  }
  exit(0);
}
