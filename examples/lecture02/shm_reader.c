// examples/lecture02/shm_reader.c
// Открывает объект разделяемой памяти и читает строку.

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

int main(void) {
    const char *name = "/urfu_lecture02_shm";
    const size_t SIZE = 4096;

    int fd = shm_open(name, O_RDONLY, 0666);
    if (fd == -1) {
        perror("shm_open");
        return EXIT_FAILURE;
    }

    void *ptr = mmap(NULL, SIZE, PROT_READ, MAP_SHARED, fd, 0);
    printf("%p\n", ptr);
    if (ptr == MAP_FAILED) {
        perror("mmap");
        close(fd);
        return EXIT_FAILURE;
    }

    printf("Reader got: %s\n", (char *)ptr);

    munmap(ptr, SIZE);
    close(fd);
    shm_unlink(name);
    return EXIT_SUCCESS;
}

