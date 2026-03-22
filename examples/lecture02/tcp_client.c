// examples/lecture02/tcp_client.c
// Подключается к localhost:12345, отправляет строку и получает эхо‑ответ.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(12345);

    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        close(sock);
        return EXIT_FAILURE;
    }

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        close(sock);
        return EXIT_FAILURE;
    }

    const char *msg = "Hello TCP!";
    if (write(sock, msg, strlen(msg)) < 0) {
        perror("write");
        close(sock);
        return EXIT_FAILURE;
    }

    char buf[256];
    ssize_t n = read(sock, buf, sizeof(buf) - 1);
    if (n < 0) {
        perror("read");
        close(sock);
        return EXIT_FAILURE;
    }

    buf[n] = '\0';
    printf("Client got: %s\n", buf);

    close(sock);
    return EXIT_SUCCESS;
}

