#include <pty.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/select.h>
#include <unistd.h>
#include <utmp.h>

int onchilddie() { return 0; }

int main() {

  /* Declaring key variables */
  int master;
  int slave;
  int pid;
  int n;
  char name[100];
  char buf[1024];
  fd_set rfd;

  char *cmd = "/bin/zsh";

  char **args = malloc(2 * sizeof(char *));
  args[0] = cmd;
  args[1] = NULL;

  if (openpty(&master, &slave, name, NULL, NULL) == -1) {
    perror("Error with openpty\n");
    exit(EXIT_FAILURE);
  }
  printf("master: %d\tslave: %d\nname: %s\n", master, slave, name);

  pid = fork();
  switch (pid) {
  case -1:
    perror("Failed to spawn fork");
    exit(EXIT_FAILURE);
  case 0: /* Child process that will spawn shell*/
    printf("Child process, this is where shell will be\n pid: %d\tppid: %d\n",
           getpid(), getppid());
    login_tty(slave);
    execvp(cmd, args);
    perror("shell failed");
    exit(EXIT_FAILURE);
    break;
  default: /* Parent process that will act as the terminal*/
    printf(
        "Parent process, this is where somehing will be\n pid: %d\tppid: %d\n",
        getpid(), getppid());
    close(slave);
    /*TODO: Implement SIGCHLD handling so that applicatin terminates correctly*/
    /*Loop for the terminal, need to keep track of fd's in different states
     * is it readble*/
    while (1) {
      FD_SET(master, &rfd);
      FD_SET(STDIN_FILENO, &rfd);

      if (select((master > STDIN_FILENO ? master : STDIN_FILENO) + 1, &rfd,
                 NULL, NULL, NULL) < 0) {
        perror("ERROR SELECT");
        exit(EXIT_FAILURE);
      }

      if (FD_ISSET(STDIN_FILENO, &rfd)) {
        n = read(STDIN_FILENO, buf, sizeof(buf));
        if (n <= 0)
          break;
        write(master, buf, n);
      }
      if (FD_ISSET(master, &rfd)) {
        n = read(master, buf, sizeof(buf));
        if (n <= 0)
          break;
        write(STDOUT_FILENO, buf, n);
      }
    }
  }

  return 0;
}
