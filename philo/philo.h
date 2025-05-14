/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 19:07:07 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/14 18:58:13 by cmoura-p         ###   ########.fr       */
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

/* COLORS */
# define RESET "\033[0m"
# define RED "\033[0;31m"
# define GREEN "\033[0;32m"
# define YELLOW "\033[0;33m"
# define BLUE "\033[0;34m"
# define PURPLE "\033[0;35m"
# define CYAN "\033[0;36m"
# define WHITE "\033[0;37m"

/* EMOJIS */
# define EMOJI_FOOD  "🍝"
# define EMOJI_SLEEP "💤"
# define EMOJI_THINK "💭"
# define EMOJI_FORK  "🍴"
# define EMOJI_DEAD  "💀"

/* PHILOSOPHERS MESSANGES */
# define PHILO_EAT   "is eating " EMOJI_FOOD
# define PHILO_SLEEP "is sleeping " EMOJI_SLEEP
# define PHILO_THINK "is thinking " EMOJI_THINK
# define PHILO_FFORK "has taken the first fork " EMOJI_FORK
# define PHILO_SFORK "has taken the second fork " EMOJI_FORK
# define PHILO_DIED  "died\n" EMOJI_DEAD

/* STRUCTS */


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
typedef struct s_table	t_table;

typedef struct s_philo
{
	int				id;
	int				num_meals;
	long			last_meal;
	bool			satisf;
	pthread_mutex_t	*first_fork;
	pthread_mutex_t	*second_fork;
	pthread_mutex_t	monitor;
	pthread_mutex_t	meal_mutex;
	pthread_t		thread_id;
	t_table			*table;
}					t_philo;

struct s_table
{
	int				num_philo;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				num_max_meals;
	long			start;
	bool			done;
	bool			dead;
	int				write_init;
	int				monitor_init;
	int				forks_init;
	int				num_thread_c;
	pthread_mutex_t	write;
	pthread_mutex_t	monitor;
	pthread_mutex_t	*forks;
	t_philo			*philos;
};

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

// dinner.c
void	dinner_starts(t_table *table);
int		dinner_over(t_table *table);
void	*philo_rotine(void *data);
void	threads_join(t_table *table);

// rotine.c
void	grab_forks(t_philo *philo);
void	sleeping(t_philo *philo);
void	thinking(t_philo *philo);
void	eating(t_philo *philo);

// monitor.c
void 	*monitoring(void *data);

// print_utils.c
int		print_error(const char *message, t_table *table);
void	print_log(char *status, t_philo *philo, char *color);

#endif
