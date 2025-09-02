#include "user/user.h"

int main(int argc, char *argv[])
{
  int p1[2], p2[2];
  pipe(p1);
  pipe(p2);

  if (fork() == 0)
  {
    close(p1[1]);
    close(p2[0]);

    char buffer[1];

    while (read(p1[0], buffer, sizeof(buffer)) == 0)
      ;
    close(p1[0]);

    int pid = getpid();
    printf("%d: received ping\n", pid);

    char *byte = "y";
    fprintf(p2[1], byte);
    close(p2[1]);

    exit(0);
  }
  else
  {
    close(p1[0]);
    close(p2[1]);

    char *byte = "y";

    write(p1[1], byte, strlen(byte));
    close(p1[1]);

    char buff[1];

    while (read(p2[0], buff, sizeof(buff)) == 0)
      ;
    close(p2[0]);

    int pid = getpid();
    printf("%d: received pong\n", pid);

    exit(0);
  }
}