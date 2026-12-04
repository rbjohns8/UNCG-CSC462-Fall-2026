#include <stdio.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <unistd.h>
#include <err.h>
#include <sysexits.h>

int main() {
   int pipe_fd[2], number; /* pipe */
   pid_t child_pid;

   /* Creating pipe (needs to be created before fork) */
   if (pipe(pipe_fd) < 0) {
      err(EX_OSERR, "pipe error");   
   }
   if ((child_pid = fork()) < 0) { 
      err(EX_OSERR, "fork error");
   }

   if (child_pid) { /* parent code */
      close(pipe_fd[1]);     /* closing write end */
      
      /* Waiting for data */
      read(pipe_fd[0], &number, sizeof(int));

      printf("Value received: %d\n", number);
      /* Why this will not work? write(STDOUT_FILENO, &number, sizeof(int)); */

      close(pipe_fd[0]);    /* closing read end */
      wait(NULL);  /* reaping */
   } else { /* child code */
      close(pipe_fd[0]);   /* closing read end */
      number = 1234;

      /* Sending data */
      write(pipe_fd[1], &number, sizeof(int));
      close(pipe_fd[1]);   /* closing write end */
   }

   return 0;
}
