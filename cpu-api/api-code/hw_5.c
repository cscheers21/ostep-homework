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
        pid_t id = wait(NULL);
        printf("child executed after parent. Wait pid is %d\n", id);
    } else {
        
        printf("parent executed before child\n");
    }
    
    return 0;
}