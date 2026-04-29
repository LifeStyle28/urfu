#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/wait.h>


/**
 * Получает физический адрес, соответствующий виртуальному адресу процесса,
 * через /proc/self/pagemap.
 *
 * Важно:
 * - работает только для текущего процесса (/proc/self)
 * - требует прав доступа к /proc/self/pagemap (обычно root)
 *
 * Примечание:
 * Для корректной работы функцию необходимо запускать с повышенными правами:
 * например через sudo.
 */
static uint64_t get_physical_addr(void *virt_addr) {
    size_t pagesize = getpagesize();

    int fd = open("/proc/self/pagemap", O_RDONLY);
    if (fd == -1) {
        perror("open pagemap");
        exit(EXIT_FAILURE);
    }

    uint64_t pagemap_record;

    // вычисление номера виртуальной страницы (VPN) по виртуальному адресу
    size_t vpn = (uintptr_t)virt_addr / pagesize;

    // перевод VPN в байтовое смещение внутри /proc/self/pagemap
    // каждая запись pagemap имеет размер 8 байт (uint64_t)
    uint64_t pagemap_offset = vpn * sizeof(uint64_t);

    // переход к записи нужной виртуальной страницы
    if (lseek(fd, pagemap_offset, SEEK_SET) == -1) {
        perror("lseek");
        exit(EXIT_FAILURE);
    }

    // чтение 64-битной записи pagemap (PFN + флаги)
    if (read(fd, &pagemap_record, sizeof(pagemap_record)) != sizeof(pagemap_record)) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    close(fd);

    // проверка: страница присутствует в RAM
    if (!(pagemap_record & (1ULL << 63))) {
        return 0; // page not present
    }

    // извлечение PFN (номер физической страницы)
    uint64_t pfn = pagemap_record & ((1ULL << 55) - 1);

    // смещение внутри страницы (offset внутри 4KB страницы)
    size_t page_offset = (uintptr_t)virt_addr % pagesize;

    // физический адрес = PFN * размер страницы + смещение внутри страницы
    return pfn * pagesize + page_offset;
}

int main(void) {
    const size_t SIZE = 4096;

    // выделение анонимного участка виртуальной памяти размером SIZE
    // PROT_READ | PROT_WRITE — страница доступна для чтения и записи
    // MAP_PRIVATE | MAP_ANONYMOUS — не связан с файлом, копирование при записи (COW), данные не сохраняются
    // fd = -1 и offset = 0 — требование для анонимного отображения
    void *ptr = mmap(NULL, SIZE,
                     PROT_READ | PROT_WRITE,
                     MAP_PRIVATE | MAP_ANONYMOUS,
                     -1, 0);

    if (ptr == MAP_FAILED) {
        perror("mmap");
        return EXIT_FAILURE;
    }

    *(int*)ptr = 42; // инициализация страницы

    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        // child
        *(int*)ptr = 100; // триггер Copy-On-Write

        printf("[CHILD]\n");
        printf("Virtual address:  %p\n", ptr);
        printf("Physical address: %lx\n", get_physical_addr(ptr));
    } else {
        wait(NULL);  // сначала ждём child, чтобы он успел изменить память и вызвать COW

        printf("[PARENT]\n");
        printf("Virtual address:  %p\n", ptr);
        printf("Physical address: %lx\n", get_physical_addr(ptr));

        wait(NULL); // ждём child, чтобы он завершился и не стал зомби
    }

    munmap(ptr, SIZE);
    return 0;
}
