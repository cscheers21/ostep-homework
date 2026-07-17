#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>

int main (void) {
    int var = 100;

    pid_t rc = fork();
    if (rc < 0) {
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if (rc == 0) {
        printf("child var unchanged: %d\n", var);
        var = 50;
        printf("child var changed: %d\n", var);

    } else {
        printf("parent var unchanged: %d\n", var);
        var = 75;
        printf("parent var changed: %d\n", var);
    }

    return 0;
}