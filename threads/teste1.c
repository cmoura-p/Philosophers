#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <semaphore.h>

#define THREAD_NUM 18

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

	sem_init(&semaforo, 0, 3);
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
/* // Threads e semaphores
void *rotina(void *arg)
{
	sem_wait(&semaforo);
	sleep(1);
 	printf("Hello from thread number %d\n", *(int*)arg);
	free(arg);
	sem_post(&semaforo);
}

int main(int argc, char **argv)
{
	pthread_t 	var[THREAD_NUM];
	int			i;
	int 		*a;

	sem_init(&semaforo, 0, 3);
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
 */
// Threads passando argumento (multiplo)
/* int	primes[10] = {1, 3, 5, 7, 11, 13, 17, 19, 23, 29};

void *rotina(void *arg)
{
	int index, soma, j;

	soma = 0;
	j = 0;
	index = *(int *)arg;
	while (j < 5)
	{
		soma = soma + primes[index + j];
		j++;
	}
	printf("Soma da Thread %d\n", soma);
	*(int *)arg = soma;
	return(arg);

}

int	main(int argc, char **argv)
{
	pthread_t	var[10];
	int			*result;
	int 		i = 0;
	int 		*r;
	int 		*a;
	int			gs;

	while (i < 2)
	{
		a = malloc(sizeof(int));
		*a = i * 5;
		if (pthread_create(&var[i], NULL, &rotina, a) != 0)
			perror("Failed creating");
		i++;
	}
	i = 0;
	while (i < 2)
	{
		if (pthread_join(var[i], (void **)&r) != 0)
			perror("Failed joining");
		i++;
		gs = gs + *r;
		free(r);
	}
	printf("Final dos testes - SOMA %d\n", gs);
	return (0);
}
*/

// Multiplos Threads e Mutex
/* int	mails = 0;
pthread_mutex_t	mutex;

void	*rotina1()
{
	int i = 0;

	while (i < 5000000)
	{
		pthread_mutex_lock(&mutex);
		i++;
		mails++;
		pthread_mutex_unlock(&mutex);
	}
}

int	main(int argc, char **argv)
{
	pthread_t	var[4];
	int			i = 0;

	pthread_mutex_init(&mutex, NULL);
	while (i < 4)
	{
		if (pthread_create(&var[i], NULL, &rotina1, NULL) != 0)
			return (1);
		printf("Criando a thread %d\n", i);
		i++;
	}
	i = 0;
	while (i < 4)
	{
		if (pthread_join(var[i], NULL) != 0)
			return (5);
		printf("Encerrando thread %d\n", i );
		i++;
	}
	pthread_mutex_destroy(&mutex);
	printf("Aprendendo sobre Threads %d\n", mails);
	return (0);
}
 */

// Threads - Simples
/* void	*rotina()
{
	int dice;
	int *value;

	value = malloc(sizeof(int));
	dice = (rand() % 6) + 1;
	printf("dentro da rotina %d\n", dice);
	*value = dice;
	return ((void *) value);

}

int	main(int argc, char **argv)
{
	srand(time(NULL));
	pthread_t	var;
	int			*result;
	int 		i = 1;

	while (i < 7)
	{
		if (pthread_create(&var, NULL, &rotina, NULL) != 0)
			return (1);
		i++;
		if (pthread_join(var, (void **) &result) != 0)
			return (2);
		printf("resulado do dado lancado %d\n", *result);
		free(result);
	}
	return (0);
} */
