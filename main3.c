#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>

static void run_child(void) {
    int loops, i;
    srandom((unsigned)(time(NULL) ^ (getpid() << 16)));

    loops = (int)(random() % 30) + 1;          /* 1..30 iterations */
    for (i = 0; i < loops; i++) {
        printf("Child Pid: %d is going to sleep!\n", (int)getpid());
        fflush(stdout);

        sleep((unsigned)(random() % 10) + 1);  /* 1..10 seconds */

        printf("Child Pid: %d is awake!\nWhere is my Parent: %d?\n",
               (int)getpid(), (int)getppid());
        fflush(stdout);
    }
    exit(0);
}

int main(void) {
    pid_t child1, child2, done;
    int i, status;

    child1 = fork();
    if (child1 < 0) { perror("fork child1"); exit(1); }
    if (child1 == 0) run_child();

    child2 = fork();
    if (child2 < 0) { perror("fork child2"); exit(1); }
    if (child2 == 0) run_child();

    /* Parent waits for both children */
    for (i = 0; i < 2; i++) {
        status = 0;
        done = wait(&status);
        if (done == (pid_t)-1) { perror("wait"); exit(1); }

        if (WIFEXITED(status)) {
            printf("Child Pid: %d has completed (exit=%d)\n",
                   (int)done, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Child Pid: %d terminated by signal %d\n",
                   (int)done, WTERMSIG(status));
        } else {
            printf("Child Pid: %d has completed\n", (int)done);
        }
        fflush(stdout);
    }
    printf("Parent Pid: %d exiting.\n", (int)getpid());
    fflush(stdout);
    return 0;
}
