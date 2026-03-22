// examples/lecture02/pipe_basic.c
// Родитель пишет строку в pipe, ребёнок читает и печатает.

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

int main(void) {
    int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe");
        return EXIT_FAILURE;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        // Дочерний процесс: читатель
        close(fd[1]); // не нужен конец для записи

        char buf[128];
        // size_t -- unsigned
        // ssize_t -- signed size_t
        ssize_t n = read(fd[0], buf, sizeof(buf) - 1); // \0
        if (n < 0) {
            printf("%i", errno);  // strtobuf
            return EXIT_FAILURE;
        }
        buf[n] = '\0';
        printf("Child got: %s\n", buf);

        close(fd[0]);
    } else {
        // Родитель: писатель
        close(fd[0]); // не нужен конец для чтения

        const char *msg = "Hello from parent via pipe!";
        if (write(fd[1], msg, strlen(msg)) < 0) {
            perror("write");
            return EXIT_FAILURE;
        }

        close(fd[1]);
    }

    return EXIT_SUCCESS;
}

