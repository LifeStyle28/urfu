// examples/lecture02/fifo_writer.c
// Пишет строку в именованный канал (FIFO).

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

int main(void) {
    const char *fifo_path = "/tmp/urfu_lecture02_fifo";

    if (mkfifo(fifo_path, 0666) == -1) {
        // Если FIFO уже существует, это не обязательно ошибка
        // perror("mkfifo");
    }

    int fd = open(fifo_path, O_WRONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    const char *msg = "Hello via FIFO!";
    if (write(fd, msg, strlen(msg)) < 0) {
        perror("write");
        close(fd);
        return EXIT_FAILURE;
    }

    close(fd);
    return EXIT_SUCCESS;
}

