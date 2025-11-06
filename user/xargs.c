#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/param.h"

int
main(int argc, char *argv[])
{
  char buf[512];
  char *args[MAXARG];
  int i;

  // Copy the command arguments (argv[1..]) into args[]
  for (i = 1; i < argc; i++) {
    args[i - 1] = argv[i];
  }

  int n = 0;
  while (1) {
    char c;
    int r = read(0, &c, 1);  // read one char from stdin
    if (r == 0) {            // EOF
      if (n > 0) {
        buf[n] = 0;
        args[i - 1] = buf;
        args[i] = 0;
        if (fork() == 0) {
          exec(args[0], args);
          fprintf(2, "exec %s failed\n", args[0]);
          exit(1);
        }
        wait(0);
      }
      break;
    }

    if (c == '\n') {
      buf[n] = 0;
      args[i - 1] = buf;
      args[i] = 0;
      if (fork() == 0) {
        exec(args[0], args);
        fprintf(2, "exec %s failed\n", args[0]);
        exit(1);
      }
      wait(0);
      n = 0;  // reset buffer for next line
    } else {
      buf[n++] = c;
    }
  }

  exit(0);
}
