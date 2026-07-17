#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>

int main (void) {
    pid_t rc = fork();
    if (rc < 0) {
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if (rc == 0) {
        char *args[] = {"ls", NULL};

        execvp(args[0], args);

        perror("exec failed\n");
        exit(1);
    } else {
        wait(NULL);
    }
    
    return 0;
}