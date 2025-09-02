#include "user/user.h"

int main(int argc, char *argv[])
{
  if (argc != 2)
  {
    char *message = "Need specify a number to sleep(trick).\n";
    write(2, message, strlen(message));
  }

  int tricks = atoi(argv[1]);
  sleep(tricks);

  exit(0);
}