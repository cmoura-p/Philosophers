#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <semaphore.h>

#define THREAD_NUM 12

sem_t	semaforo;

// Semaphores na pratica com fila de login
void *rotina(void *arg)
{
	printf("User (%d) waiting in the loggin queue\n", *(int*)arg);
	sem_wait(&semaforo);
	printf("User (%d) logged in\n", *(int*)arg);
	sleep(rand() % 5 + 1);
	printf("User (%d) logged out\n", *(int*)arg);
	sem_post(&semaforo);
	free(arg);
}

int main(int argc, char **argv)
{
	pthread_t 	var[THREAD_NUM];
	int			i;
	int 		*a;

	sem_init(&semaforo, 0, 3);					//inicializa o semaforo
	i = 0;
	while (i < THREAD_NUM)
	{
 		a = malloc(sizeof(int));
		*a = i;
		if (pthread_create(&var[i], NULL, &rotina, a) != 0)
		{
			perror("Failed to create thread");
		}
		i++;
	}
	i = 0;
	while (i < THREAD_NUM)
	{
 		if (pthread_join(var[i], NULL) != 0)
		{
			perror("Failed to join thread");
		}
		i++;
	}
	sem_destroy(&semaforo);
	return (0);
}
