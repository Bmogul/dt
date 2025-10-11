#include <asm-generic/errno-base.h>
#include <poll.h>
#include <pty.h>
#include <signal.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/poll.h>
#include <sys/select.h>
#include <sys/wait.h>
#include <termios.h>
#include <unistd.h>
#include <utmp.h>

#include "termios_printer.h"

int pid;

void onChildDie(int sig) {

  int stat;
  int deadChild;
  (void)sig;
  deadChild = waitpid(pid, &stat, WNOHANG);

  if (deadChild != pid)
    return;

  printf("CHILD PROCESS TERMINATED\n");
  exit(0);
}

int forwardFD(int fdR, int fdW, char *buffer, size_t bufferSize) {
  int n = read(fdR, buffer, bufferSize);
  if (n <= 0)
    return -1;
  write(fdW, buffer, n);
  return 0;
}

void run(int master) {
  char buf[BUFSIZ];
  int pollReturn;
  struct pollfd fds[2];

  fds[0].fd = STDIN_FILENO;
  fds[0].events = POLLIN;
  fds[1].fd = master;
  fds[1].events = POLLIN;

  while (1) {

    pollReturn = poll(fds, 2, -1);
    if (pollReturn < 0) {
      if (pollReturn == EINTR)
        continue;
      perror("select");
      exit(EXIT_FAILURE);
    }

    if (fds[0].revents & POLLIN)
      if (forwardFD(STDIN_FILENO, master, buf, sizeof(buf)) < 0)
        break;
    if (fds[1].revents & POLLIN)
      if (forwardFD(master, STDOUT_FILENO, buf, sizeof(buf)) < 0)
        break;
  }
}

int main() {

  /* Declaring key variables */
  int master;
  int slave;
  char name[100];
  char *cmd = "/bin/zsh";
  char **args = malloc(2 * sizeof(char *));
  struct termios termios_p;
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

    /*Termios configure*/
    tcgetattr(slave, &termios_p);

      print_termios_config(termios_p);
    cfmakeraw(&termios_p);

    termios_p.c_lflag |= (ECHO | ISIG | ICANON); /* baseline terminal */
    tcsetattr(slave, TCSADRAIN, &termios_p);
      print_termios_config(termios_p);

    setenv("TERM", "xterm-256color", 1);

    execvp(cmd, args);
    perror("shell failed");
    exit(EXIT_FAILURE);
    break;

  default: /* Parent process that will act as the terminal*/
    printf(
        "Parent process, this is where somehing will be\n pid: %d\tppid: %d\n",
        getpid(), getppid());

    close(slave);
    signal(SIGCHLD, onChildDie);
    /*Loop for the terminal, need to keep track of fd's in different states
     * is it readble*/

    run(master);
  }

  return 0;
}
