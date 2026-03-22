// examples/lecture02/shm_writer.c
// Создаёт объект разделяемой памяти и записывает туда строку.

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>

int main(void) {
    const char *name = "/urfu_lecture02_shm";
    const size_t SIZE = 4096;

    int fd = shm_open(name, O_CREAT | O_RDWR, 0666);
    if (fd == -1) {
        perror("shm_open");
        return EXIT_FAILURE;
    }

    if (ftruncate(fd, SIZE) == -1) {
        perror("ftruncate");
        close(fd);
        return EXIT_FAILURE;
    }

    void *ptr = mmap(NULL, SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    printf("%p\n", ptr);
    if (ptr == MAP_FAILED) {
        perror("mmap");
        close(fd);
        return EXIT_FAILURE;
    }

    const char *msg = "Hello from shared memory!";
    memcpy(ptr, msg, strlen(msg) + 1);

    printf("Writer wrote message to shared memory.\n");

    munmap(ptr, SIZE);
    close(fd);
    return EXIT_SUCCESS;
}

