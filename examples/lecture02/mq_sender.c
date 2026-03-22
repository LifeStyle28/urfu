// examples/lecture02/mq_sender.c
// Отправляет строку в POSIX очередь сообщений.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#ifdef __linux__
#include <mqueue.h>
#elif defined(__APPLE__)
// POSIX message queues are not supported on macOS.
// You might need to use System V IPC (msgget, msgsnd, msgrcv) or Mach ports.
#error "POSIX message queues are not supported on macOS. Please use an alternative IPC mechanism."
#endif

int main(void) {
    const char *queue_name = "/urfu_lecture02_mq";

    struct mq_attr attr;
    attr.mq_flags = 0;
    attr.mq_maxmsg = 10;
    attr.mq_msgsize = 128;
    attr.mq_curmsgs = 0;

    mqd_t mq = mq_open(queue_name, O_CREAT | O_WRONLY, 0666, &attr);
    if (mq == (mqd_t)-1) {
        perror("mq_open");
        return EXIT_FAILURE;
    }

    const char *msg = "Hello via MQ!";
    if (mq_send(mq, msg, strlen(msg) + 1, 0) == -1) {
        perror("mq_send");
        mq_close(mq);
        return EXIT_FAILURE;
    }

    printf("Sender sent message.\n");

    mq_close(mq);
    return EXIT_SUCCESS;
}

