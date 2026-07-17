#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>

int main (int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "no file specified\n");
        exit(1);
    }

    int fd = open(argv[1], O_RDWR);
    if (fd < 0) {
        fprintf(stderr, "failed to open file\n");
        exit(1);
    }

    pid_t rc = fork();
    if (rc < 0) {
        fprintf(stderr, "fork failed\n");
        exit(1);
    } else if (rc == 0) {
        char child_buffer[12];

        int child_read = read(fd, child_buffer, sizeof(child_buffer));
        if (child_read < 0) {
            fprintf(stderr, "failed to read child\n");
        }

        printf("number of bytes read by child: %d\n", child_read);
        write(STDOUT_FILENO, child_buffer, child_read);
        printf("\n");
    } else {
        char parent_buffer[12];

        int par_read = read(fd, parent_buffer, sizeof(parent_buffer));
        if (par_read < 0) {
            fprintf(stderr, "failed to read parent\n");
        }

        printf("number of bytes read by parent: %d\n", par_read);
        write(STDOUT_FILENO, parent_buffer, par_read);
        printf("\n");
    }

    close(fd);
    return 0;
}