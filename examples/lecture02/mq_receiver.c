// examples/lecture02/mq_receiver.c
// Принимает строку из POSIX очереди сообщений и удаляет очередь.

#include <stdio.h>
#include <stdlib.h>
#include <mqueue.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

int main(void) {
    const char *queue_name = "/urfu_lecture02_mq";

    mqd_t mq = mq_open(queue_name, O_RDONLY);
    if (mq == (mqd_t)-1) {
        perror("mq_open");
        return EXIT_FAILURE;
    }

    char buf[128];
    unsigned int prio = 0;
    ssize_t n = mq_receive(mq, buf, sizeof(buf), &prio);
    if (n == -1) {
        perror("mq_receive");
        mq_close(mq);
        return EXIT_FAILURE;
    }

    printf("Receiver got: %s (prio=%u)\n", buf, prio);

    mq_close(mq);
    mq_unlink(queue_name);
    return EXIT_SUCCESS;
}

