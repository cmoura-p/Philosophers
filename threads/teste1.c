#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
<<<<<<< HEAD
#include <semaphore.h>
=======
#include <sys/time.h>
>>>>>>> 56c3c8b7a9ae3a2c9a0143d82e56ad0989197eeb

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
// Nesse exercicio eu crio 4 threads
// cada thread vai incrementar uma x quantidade
// de emails conforme o limite definido
// ao final eu imprimo o total de emails

int	mails = 0;
pthread_mutex_t	mutex;

void	*rotina1(void *arg)
{

	int id = *(int *)arg;
	int i = 0;

	while (i < 1000000)
	{
//		pthread_mutex_lock(&mutex);
		mails++;
//		pthread_mutex_unlock(&mutex);
		i++;
	}
	printf("Thread #%d finalizou\n", id);
	return NULL;
}
long long timestamp()
{
	struct timeval tv;

	gettimeofday(&tv, NULL);
	return(tv.tv_sec * 1000LL + tv.tv_usec / 1000);
}
int	main(void)
{
	pthread_t	var[4];
	int			i = 0;
	int			ids[4];
	long long	start;
	long long	end;

	pthread_mutex_init(&mutex, NULL);
	start = timestamp();
	while (i < 4)
	{
		ids[i] = i + 1;
		if (pthread_create(&var[i], NULL, &rotina1, &ids[i]) != 0)
			return (1);
		printf("Thread #%d criada\n", ids[i]);
		i++;
	}
	i = 0;
	while (i < 4)
	{
		if (pthread_join(var[i], NULL) != 0)
			return (2);
		printf("Thread #%d encerrada\n", ids[i]);
		i++;
	}
	end = timestamp();
	pthread_mutex_destroy(&mutex);
	printf("Numero final de emails %d\n", mails);
	printf("Tempo utilizado %lld ms\n", end - start);
	return (0);
}

// Threads - Simples
// Rolando os dados devolve o resultado
// encontrado no dado
// para a funcao principal
/* void	*roll_dice()
{
	int dice;
	int *value;

	value = malloc(sizeof(int));
	dice = (rand() % 6) + 1;
	printf("Rolando os dados %d\n", dice);
	*value = dice;
	return ((void *) value);

}

int	main(int argc, char **argv)
{
	srand(time(NULL));
	pthread_t	th;
	int			*result;
	int 		i = 1;

	while (i < 7)
	{
		if (pthread_create(&th, NULL, &roll_dice, NULL) != 0)
			return (1);
		if (pthread_join(th, (void **) &result) != 0)
			return (2);
		printf("Dado lancado %d\n", *result);
		free(result);
		i++;
	}
	return (0);
}
 */
