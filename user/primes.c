#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void
sieve(int leftpipe[2])
{
  close(leftpipe[1]); // close write end of input pipe
  int prime;
  // Read the first number -> it is a prime
  if (read(leftpipe[0], &prime, sizeof(prime)) == 0) {
    close(leftpipe[0]);
    exit(0);
  }

  printf("prime %d\n", prime);

  int rightpipe[2];
  pipe(rightpipe);

  int pid = fork();
  if (pid == 0) {
    // Child process: continue the sieve with the new pipe
    close(rightpipe[1]);
    sieve(rightpipe);
  } else {
    // Parent process: filter numbers
    close(rightpipe[0]);
    int num;
    while (read(leftpipe[0], &num, sizeof(num)) != 0) {
      if (num % prime != 0) {
        write(rightpipe[1], &num, sizeof(num));
      }
    }
    close(leftpipe[0]);
    close(rightpipe[1]);
    wait(0);
  }

  exit(0);
}

int
main(int argc, char *argv[])
{
  int p[2];
  pipe(p);

  int pid = fork();
  if (pid == 0) {
    sieve(p);
  } else {
    close(p[0]); // close read end
    for (int i = 2; i <= 35; i++) {
      write(p[1], &i, sizeof(i)); // write 2~35 into pipe
    }
    close(p[1]); // important: signal EOF to child
    wait(0);
  }
  exit(0);
}
