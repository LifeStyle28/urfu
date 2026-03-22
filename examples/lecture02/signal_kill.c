/*
 * examples/lecture02/signal_kill.c
 * Родитель создаёт потомка; потомок ждёт сигнал; родитель через паузу отправляет kill(pid, SIGUSR1).
 */

#define _POSIX_C_SOURCE 200809L
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static volatile sig_atomic_t child_done = 0;
static volatile sig_atomic_t term_done = 0;

static void child_handler(int sig) {
	switch (sig)
	{
		case SIGUSR1:
		case SIGUSR2:
			child_done = 1;
		case SIGTERM:
			term_done = 1;
	}
}

int main(void) {
	pid_t pid = fork();
	if (pid < 0) {
		perror("fork");
		return EXIT_FAILURE;
	}

	if (pid == 0) {
		/* Дочерний процесс: установить обработчик и ждать сигнал */
		struct sigaction sa = {
			.sa_handler = child_handler,
			.sa_flags   = 0,
		};
		sigemptyset(&sa.sa_mask);
		if (sigaction(SIGUSR1, &sa, NULL) == -1) {
			perror("sigaction");
			return EXIT_FAILURE;
		}
		printf("Child %d: жду SIGUSR1...\n", getpid());
		while (!child_done)
			sleep(1);
		printf("Child: получил SIGUSR1, завершаюсь.\n");
		return EXIT_SUCCESS;
	}

	/* Родитель: подождать и отправить сигнал потомку */
	printf("Parent: потомок PID = %d\n", pid);
	sleep(2);
	if (kill(pid, SIGUSR1) == -1) {
		perror("kill");
		return EXIT_FAILURE;
	}
	printf("Parent: отправил SIGUSR1 потомку.\n");

	/* Дождаться завершения потомка */
	while (waitpid(pid, NULL, 0) < 0);
	printf("Parent: потомок завершён.\n");
	return EXIT_SUCCESS;
}
