#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void)
{
    int fd[2];
    if (pipe(fd) < 0) {
        fprintf(stderr, "pipe failed\n");
        exit(1);
    }

    pid_t child1 = fork();
    if (child1 < 0)
    {
        fprintf(stderr, "fork failed\n");
        exit(1);
    }
    if (child1 == 0)
    {
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);

        char *args[] = {"ls", NULL};

        execvp(args[0], args);

        perror("exec ls failed");
        exit(1);
    }
    
    pid_t child2 = fork();
    if (child2 < 0)
    {
        fprintf(stderr, "fork failed\n");
        exit(1);
    }
    if (child2 == 0)
    {
        close(fd[1]);
        dup2(fd[0], STDIN_FILENO);
        close(fd[0]);

        char *args[] = {"wc", NULL};

        execvp(args[0], args);

        perror("exec wc failed");
        exit(1);
    }
    close(fd[0]);
    close(fd[1]);

    waitpid(child1, NULL, 0);
    waitpid(child2, NULL, 0);

    return 0;
}