/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 22:29:19 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/14 00:00:22 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	threads_init(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->num_philo)
	{
		if (pthread_create(&table->philos[i].thread_id, NULL, &philo_rotine, \
			&table->philos[i]) != 0)
			return (print_error("Couldn't CREATE thread", table));
		i++;
	}
	return (1);
}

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
		if (philo->id % 2 != 0)
		{
			philo->second_fork = &table->forks[i];
			philo->first_fork = &table->forks[(i + 1) % table->num_philo];
		}
		i++;
	}
}

static int	mutex_init(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->num_philo)
	{
		if (pthread_mutex_init(&table->forks[i], NULL) != 0)
			return (print_error("Couldn't INIT mutex", table));
		i++;
	}
	if (pthread_mutex_init(&table->write, NULL))
		return (print_error("Couldn't INIT mutex", table));
	if (pthread_mutex_init(&table->monitor, NULL))
		return (print_error("Couldn't INIT mutex", table));
	return (1);
}

int	data_init(t_table *table)
{
	table->end = false;
	table->dead = false;
	table->forks = malloc(sizeof(pthread_mutex_t) * table->num_philo);
	if (!table->forks)
		return (print_error("Malloc error on table->forks\n", NULL));
	table->philos = malloc(sizeof(t_philo) * table->num_philo);
	if (!table->philos)
		return (print_error("Malloc error on table->philos\n", table));
	if (mutex_init(table) == 0)
		return (0);
	printf("Voltou OK do mutex_init\nJa tem 2 mallocs\n");
	philo_init(table);
	threads_init(table);
	return (1);
}
