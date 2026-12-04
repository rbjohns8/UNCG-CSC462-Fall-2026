#include <stdio.h>
#include <sysexits.h> 
#include <err.h> 
#include <unistd.h>    /* Required by fork(), getpid, getppid */
#include <sys/types.h> /* Required by pid_t */
#include <sys/wait.h> /* Required by wait */

int main() {
	int value = 10, i;
	pid_t process_id;

	printf("Parent process id of main process: %d\n", getppid());

	if ((process_id = fork()) < 0) {
		err(EX_OSERR, "fork error");
	}

	if (process_id != 0) { /* Parent code */
		/*for (i = 0; i < 36000000; i++) {}*/
		printf("Parent result: %d\n", value / 2);
		printf("Parent pid = %d; Child pid = %d\n", getpid(), process_id);
		wait(NULL);
	} else {  /* Child code */
		printf("Child result: %d\n", value * value);
		printf("Child pid = %d; My parent pid = %d\n", getpid(), getppid());
	}

	return 0;
}
