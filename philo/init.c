/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 22:29:19 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/17 12:18:36 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	philo_init(t_table *table)
{
	int		i;
	t_philo	*philo;

	i = 0;
	table->start = get_time_ms();
	while (i < table->num_philo)
	{
		philo = &table->philos[i];
		philo->table = table;
		philo->id = i + 1;
		philo->num_meals = 0;
		philo->satisf = false;
		philo->last_meal = table->start;
		philo->first_fork = &table->forks[i];
		philo->second_fork = &table->forks[(i + 1) % table->num_philo];
/* 		if (philo->id % 2 == 0)
		{
			philo->second_fork = &table->forks[i];
			philo->first_fork = &table->forks[(i + 1) % table->num_philo];
		}
 */		i++;
	}
}

static int	mutex_init(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->num_philo)
	{
		table->forks_init = i;
		if (pthread_mutex_init(&table->forks[i], NULL) != 0)
			return (print_error("Couldn't INIT mutex", table));
		i++;
	}
	if (pthread_mutex_init(&table->writemtx, NULL) != 0)
		return (print_error("Couldn't INIT mutex", table));
	table->write_init = 1;
	if (pthread_mutex_init(&table->monitor, NULL) != 0)
		return (print_error("Couldn't INIT mutex", table));
	table->monitor_init = 1;
	return (1);
}

int	data_init(t_table *table)
{
	table->done = false;
	table->dead = false;
	table->forks_init = 0;
	table->monitor_init = 0;
	table->write_init = 0;
	table->num_thread_c = 0;
	table->forks = malloc(sizeof(pthread_mutex_t) * table->num_philo);
	if (!table->forks)
		return (print_error("Malloc error on table->forks\n", NULL));
	table->philos = malloc(sizeof(t_philo) * table->num_philo);
	if (!table->philos)
		return (print_error("Malloc error on table->philos\n", table));
	if (mutex_init(table) == 0)
		return (0);
	philo_init(table);
	return (1);
}

int	threads_init(t_table *table)
{
	int	i;

	i = 0;
	table->start = get_time_ms();
	while (i < table->num_philo)
	{
		table->num_thread_c = i;
		if (pthread_create(&table->philos[i].thread_id, NULL, philo_routine, \
			&table->philos[i]) != 0)
			return (print_error("Couldn't CREATE thread", table));
		i++;
	}
	return (1);
}
