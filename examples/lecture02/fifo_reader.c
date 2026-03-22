// examples/lecture02/fifo_reader.c
// Читает строку из именованного канала (FIFO).

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main(void) {
    const char *fifo_path = "/tmp/urfu_lecture02_fifo";

    int fd = open(fifo_path, O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    char buf[128];
    ssize_t n = read(fd, buf, sizeof(buf) - 1);
    if (n < 0) {
        perror("read");
        close(fd);
        return EXIT_FAILURE;
    }

    if (n > 0) {
        buf[n] = '\0';
        printf("Reader got: %s\n", buf);
    }

    close(fd);
    return EXIT_SUCCESS;
}

