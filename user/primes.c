#include "user/user.h"

void primes(int pre[]);

int main(int argc, char *argv[])
{
  int p[2];
  pipe(p);

  primes(p);

  for (int i = 2; i <= 35; i++)
  {
    write(p[1], &i, sizeof(int));
  }
  close(p[0]);
  close(p[1]);

  wait(0);
  exit(0);
}

void primes(int pre[])
{
  if (fork() == 0)
  {
    int next[2];
    pipe(next);

    close(pre[1]);
    close(0);
    dup(pre[0]);
    close(pre[0]);

    int is_forked = 0;

    int *number = (int *)sbrk(sizeof(int));
    read(0, number, sizeof(int));
    int prime = *number;
    printf("prime %d\n", prime);
    while (read(0, number, sizeof(int)) != 0)
    {
      if (*number % prime != 0)
      {
        if (is_forked == 0)
        {
          primes(next);
          is_forked = 1;
        }
        write(next[1], number, sizeof(int));
      }
    }

    close(next[0]);
    close(next[1]);
    wait(0);

    exit(0);
  }
}
