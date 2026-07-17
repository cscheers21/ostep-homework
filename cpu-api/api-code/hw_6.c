#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void)
{
    pid_t rc = fork();
    if (rc < 0)
    {
        fprintf(stderr, "fork failed\n");
        exit(1);
    }
    else if (rc == 0)
    {
        printf("child executed\n");
    }
    else
    {
        waitpid(rc, NULL, 0);
        printf("parent executed after child with pid %d\n", rc);
    }

    return 0;
}