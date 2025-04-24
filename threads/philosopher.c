#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/time.h>

#define N 7

pthread_mutex_t garfos[N];
int				refeicoes[N];

const char	*get_philo_name(int id)
{
	static const char	*name[5];

	name[0] = "Platao";
	name[1] = "Socrates";
	name[2] = "Blavatsky";
	name[3] = "Aristoteles";
	name[4] = "Kant";

	if (id < 0 || id > 4)
		return ("Desconhecido");
	return (name[id]);
}
void	log_jantar(const char *msg, int id)
{
	struct timeval tv;
	const char *cores[N] = {
		"\033[1;31m", // vermelho
		"\033[1;32m", // verde
		"\033[1;33m", // amarelo
		"\033[1;34m", // azul
		"\033[1;35m"  // roxo
	};
	const char *reset = "\033[0m";
	gettimeofday(&tv, NULL);
	printf("%s[%ld.%06ld] %s: %s%s\n",
		cores[id], tv.tv_sec, tv.tv_usec, get_philo_name(id), msg, reset);
}
void	*jantar(void *arg)
{
	int id = *(int *)arg;
	int	i = 0;
	int esquerda = id;
	int direita = (id + 1) % N;

	while (i < 3)
	{
		log_jantar("Esta pensando...", id);
		usleep(3000000);

		if (id % 2 == 0)
		{
			pthread_mutex_lock(&garfos[esquerda]);
			pthread_mutex_lock(&garfos[direita]);
		}
		else
		{
			pthread_mutex_lock(&garfos[direita]);
			pthread_mutex_lock(&garfos[esquerda]);
		}

 		log_jantar("Pegou os garfos", id);
		usleep(200000);
		refeicoes[id]++;
		i++;

		log_jantar("Comendo", id);
		usleep(5000000);

		log_jantar("Largou os garfos", id);
		pthread_mutex_unlock(&garfos[direita]);
		pthread_mutex_unlock(&garfos[esquerda]);
		usleep(100000);
	}
	printf("%s terminou de comer\n", get_philo_name(id));
	pthread_exit(NULL);
}
int main(void)
{
	pthread_t	filosofos[N];
	int			ids[N];
	int			i = 0;

	while(i < N)
	{
		pthread_mutex_init(&garfos[i], NULL);
		i++;
	}

	printf("O jantar vai comecar\n");
	i = 0;
	while(i < N)
	{
		ids[i] = i;
		pthread_create(&filosofos[i], NULL, &jantar, &ids[i]);
		i++;
	}

	i = 0;
	while(i < N)
	{
		pthread_join(filosofos[i], NULL);
		i++;
	}

	i = 0;
	while(i < N)
	{
		pthread_mutex_destroy(&garfos[i]);
		i++;
	}

	i = 0;
	while(i < N)
	{
		printf("%s comeu %d vezes\n", get_philo_name(i), refeicoes[i]);
		i++;
	}

	return 0;
}
// cc -g -o philo -pthread philosopher.c
