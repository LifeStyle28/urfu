/*
 * examples/lecture02/signal_handler.c
 * Перехват SIGINT (Ctrl+C): обработчик выставляет флаг, main завершает цикл и выходит.
 */

#define _POSIX_C_SOURCE 200809L
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static volatile sig_atomic_t got_sigint = 0;

static void on_sigint(int sig) {
	(void)sig;
	got_sigint = 1;
}

int main(void) {
	struct sigaction sa = {
		.sa_handler = on_sigint,
		.sa_flags   = 0,
	};
	sigemptyset(&sa.sa_mask);

	if (sigaction(SIGINT, &sa, NULL) == -1) {
		perror("sigaction");
		return EXIT_FAILURE;
	}

	printf("Нажмите Ctrl+C для выхода. PID = %d\n", getpid());

	while (!got_sigint) {
		/* Имитация работы */
		sleep(1);
		printf(".");
		fflush(stdout);
	}

	printf("\nПолучен SIGINT, выход.\n");
	return EXIT_SUCCESS;
}
