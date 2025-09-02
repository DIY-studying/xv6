#include "user/user.h"
#include "kernel/param.h"

void exec_program(char *argv[])
{
  if (fork() == 0)
  {

    exec(argv[0], argv);
    fprintf(2, "%s not a vaild commanf.\n", argv[0]);
    exit(0);
  }
}

int readline(char *argv[], int current_argc, int words)
{
  char buff[1024];
  int n = 0;
  while (read(0, buff + n, 1))
  {
    if (n == 1022)
    {
      fprintf(2, "line to long.");
      exit(1);
    }
    if (buff[n] == '\n')
    {
      break;
    }
    n++;
  }
  if (n == 0)
    return 0;
  int offset = 0;
  char *p = buff;
  while (offset < n)
  {
    while (buff[offset] == ' ' && offset < n)
    {
      buff[offset++] = 0;
    }
    p = &buff[offset];
    while (buff[offset] != ' ' && offset < n)
    {
      offset++;
    }
    buff[offset++] = 0;
    if (strlen(p) == 0 || words == 0)
      break;
    argv[current_argc] = malloc(strlen(p) + 1);
    strcpy(argv[current_argc], p);
    current_argc++;
    words--;
  }

  argv[current_argc] = 0;
  current_argc++;

  return current_argc;
}

int main(int argc, char *argv[])
{
  if (argc == 1 || argc > MAXARG)
  {
    fprintf(2, "usage: xargs [-n] [arg_per_line] <program> [program_argument]\n");
    exit(0);
  }

  int program_start = 1;
  int arg_per_line = MAXARG;

  if (strcmp(argv[1], "-n") == 0 && argc >= 4)
  {
    arg_per_line = atoi(argv[2]);
    program_start = 3;
    if (arg_per_line <= 0 && arg_per_line > MAXARG)
    {
      fprintf(2, "wrong number, it must be great 0 and less %d.\n", MAXARG);
      exit(0);
    }
  }

  char *charBuff[MAXARG + 1];
  int current_argc = 0;

  for (int i = program_start; i < argc; i++)
  {
    charBuff[current_argc] = malloc(strlen(argv[i]) + 1);
    strcpy(charBuff[current_argc], argv[i]);
    current_argc++;
  }

  while (readline(charBuff, current_argc, arg_per_line) != 0)
  {
    exec_program(charBuff);
    wait(0);
  }

  exit(0);
}