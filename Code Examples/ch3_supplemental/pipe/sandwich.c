#include <stdio.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <unistd.h>
#include <err.h>
#include <sysexits.h>
#include <string.h>

#define MAX_LEN 80

int main() {
   int pipe_fd[2]; /* pipe */
   char sandwich[MAX_LEN]; 
   pid_t child_pid;

   /* Creating the area where sandwich will be placed */
   if (pipe(pipe_fd) < 0) {
      err(EX_OSERR, "pipe error");   
   }
   if ((child_pid = fork()) < 0) { 
      err(EX_OSERR, "fork error");
   }

   if (child_pid) { /* parent code (eats the sandwich) */
      ssize_t bytes_read; 

      close(pipe_fd[1]);     /* closing write end */
      bytes_read = read(pipe_fd[0], sandwich, MAX_LEN);

      write(STDOUT_FILENO, sandwich, bytes_read);
      close(pipe_fd[0]);    /* closing read end */

      wait(NULL);  /* reaping */
   } else { /* child code (prepares the sandwich) */
      const char *bread_cheese_sandwich = "BreadCheeseBread";
      close(pipe_fd[0]);   /* closing read end */

      write(pipe_fd[1], bread_cheese_sandwich, strlen(bread_cheese_sandwich));
      close(pipe_fd[1]);   /* closing write end */
   }

   return 0;
}
