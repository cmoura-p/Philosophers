/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 19:07:07 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/11 18:03:36 by cmoura-p         ###   ########.fr       */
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

typedef struct s_table t_table;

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
	int				id;
	int				num_meals;
	long			last_meal;
	bool			satisf;
	pthread_mutex_t	*first_fork;
	pthread_mutex_t	*second_fork;
	pthread_t		thread_id;
	t_table			*table;
}					t_philo;

struct s_table
{
	int				num_philo;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				num_meals;
	long			start;
	bool			end;
	bool			ready;
	pthread_mutex_t	write;
	pthread_mutex_t	monitor;
	pthread_mutex_t	*forks;
	t_philo			*philos;
};

// utils.c
void		error_exit(const char *error);
long		get_time_ms(void);
void		check_pthread(int status);
bool		negative(char c);
bool		isnum(char c);

//main.c
bool		parsing_input(t_table *table, char **av);

bool		data_init(t_table *table);
void		threads_init(t_table *table);

void		dinner_starts(t_table *table);
void		*dinner_time(void *data);

void		clean_up(t_table *table);

// controls.c
void		*malloc_control(size_t bytes);
void		mutex_control(pthread_mutex_t *mutex, t_action action);
void		thread_control(pthread_t *thread, void *(*func)(void *),
			void *data, t_action action);

#endif


