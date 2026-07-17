#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>

//can just use wait() instead of pipe
int main(void) {
    int fd[2];
    pipe(fd);
    pid_t rc = fork();
    if (rc < 0) {
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if (rc == 0) {
        char c = 'x';
        printf("hello\n");
        write(fd[1], &c, 1);
    } else {
        close(fd[1]);

        char c;
        read(fd[0], &c, 1);
        printf("goodbye\n");
    }

    return 0;
}
