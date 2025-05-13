/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 19:07:07 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/14 00:29:38 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <pthread.h>
# include <unistd.h>
# include <sys/time.h>
# include <stdbool.h>
# include <limits.h>

/* EMOJIS */
# define EMOJI_ERROR "❌"
# define EMOJI_CHECK "✅😋"
# define EMOJI_WARNING "⚠️"
# define EMOJI_MEAL " 🍝"
# define EMOJI_FORK " 🍴"
# define EMOJI_SLEEP " 😴"
# define EMOJI_THINK " 🧐"
# define EMOJI_DEAD "🪦💀"

/* COLORS */
# define RESET "\033[0m"
# define RED "\033[0;31m"
# define GREEN "\033[0;32m"
# define YELLOW "\033[0;33m"
# define BLUE "\033[0;34m"
# define PURPLE "\033[0;35m"
# define CYAN "\033[0;36m"

/* PHILOSOPHERS MESSANGES */
# define PHILO_EAT "is eating"
# define PHILO_SLEEP "is sleeping"
# define PHILO_THINK "is thinking"
# define PHILO_FFORK "has taken the first fork"
# define PHILO_SFORK "has taken the second fork"
# define PHILO_DIED "died\n"
# define PHILO_DONE "\nDinner is over"
/*
# define PHILO_EAT "is eating"EMOJI_FOOD
# define PHILO_SLEEP "is sleeping"EMOJI_SLEEP
# define PHILO_THINK "is thinking"EMOJI_THINK
# define PHILO_FFORK "has taken the first fork"EMOJI_FORK
# define PHILO_SFORK "has taken the second fork"EMOJI_FORK
# define PHILO_DIED "died\n"EMOJI_DEAD
# define PHILO_DONE RESET YELLOW "\nDinner is over"EMOJI_CHECK
*/
/* STRUCTS */

typedef struct s_table	t_table;

typedef enum e_action
{
	LOCK,
	UNLOCK,
	CREATE,
	JOIN,
	INIT,
	DESTROY,
	DETACH
}			t_action;

typedef struct s_philo
{
	int				id;					//
	int				num_meals;			//
	long			last_meal;	// CALCULAR A HORA DE MORRER
	bool			satisf;		// STATUS
	pthread_mutex_t	*first_fork;		//
	pthread_mutex_t	*second_fork;		//
	pthread_mutex_t	monitor;
	pthread_t		thread_id;			//
	t_table			*table;				//
}					t_philo;
// O DA JULIA TEM INT EATING E PTHREAD_MUTEX_T LOCK
// O DA DANI NAO TEM STATUS, O RESTO EH IGUAL AO MEU

struct s_table
{
	int				num_philo;		//JD
	long			time_to_die;	//JD
	long			time_to_eat;	//JD
	long			time_to_sleep;	//JD
	int				num_max_meals;	//JD
	long			start;			//JD
	bool			end;			//J
	bool			dead;
	pthread_mutex_t	write;			//JD
	pthread_mutex_t	monitor;	//D TALVEZ SEJA O LOCK
	pthread_mutex_t	*forks;			//JD
	t_philo			*philos;		//JD
};
// JULIA MANTEM O PTHREAD_MUTEX_T LOCK MAS NAO TEM MONITOR
// TAMBEM TEM UM PTHREAD_T *TID E UM INTE DEAD
// DANI TEM IS_DEAD E IS_SATISFIED
// DANI NAO TEM UM PTHREAD_T *TID
// NENHUMA DAS DUAS TEM READY

// utils.c
long	get_time_ms(void);
bool	negative(char c);
bool	isnum(char c);
int		ft_strcmp(char *s1, char *s2);
int		ft_sleep(long time);

//clear.c
void	free_to_exit(t_table *table);
void	clean_exit(t_table *table);

//main.c
int		parsing_input(t_table *table, char **av);

int		data_init(t_table *table);
int		threads_init(t_table *table);

void	dinner_starts(t_table *table);
void	*philo_rotine(void *data);

// rotine.c
void	grab_forks(t_philo *philo);
void	sleeping(t_philo *philo);

// print_utils.c
int		print_error(const char *message, t_table *table);
void	print_log(char *status, t_philo *philo, char *color);

#endif
