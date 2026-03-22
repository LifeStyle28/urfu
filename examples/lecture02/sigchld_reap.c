/*
 * examples/lecture02/sigchld_reap.c
 * Обработка SIGCHLD: родитель перехватывает сигнал и в обработчике вызывает waitpid,
 * чтобы собрать завершённых потомков и не допустить зомби.
 */

#define _POSIX_C_SOURCE 200809L
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

static void sigchld_handler(int sig) {
	(void)sig;
	/* Собираем всех завершённых потомков; WNOHANG — не блокироваться */
	while (waitpid(-1, NULL, WNOHANG) > 0);
}

int main(void) {
	struct sigaction sa = {
		.sa_handler = sigchld_handler,
		.sa_flags   = SA_RESTART | SA_NOCLDSTOP, /* не получать SIGCHLD при остановке (Ctrl+Z) */
	};
	sigemptyset(&sa.sa_mask);

	if (sigaction(SIGCHLD, &sa, NULL) == -1) {
		perror("sigaction");
		return EXIT_FAILURE;
	}

	printf("Родитель PID = %d: порождаю трёх потомков.\n", getpid());

	for (int i = 0; i < 3; i++) {
		pid_t pid = fork();
		if (pid < 0) {
			perror("fork");
			return EXIT_FAILURE;
		}
		if (pid == 0) {
			/* Потомок: пожить немного и выйти с кодом i */
			sleep(1 + (unsigned)i);
			printf("  Потомок %d (PID %d) завершается с кодом %d\n", i, getpid(), i);
			_exit(i);
		}
		printf("  Запущен потомок PID = %d\n", pid);
	}

	printf("Родитель: жду 5 секунд (SIGCHLD обработаются асинхронно).\n");
	sleep(5);
	printf("Родитель: конец (зомби не остаётся благодаря waitpid в обработчике).\n");
	return EXIT_SUCCESS;
}
