/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 22:29:19 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/13 01:28:04 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	threads_init(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->num_philo)
	{
		thread_control(&table->philos[i].thread_id, dinner_time, &table->philos[i], CREATE);
		i++;
	}
}
static void	philo_init(t_table *table)
{
	int		i;
	t_philo	*philo;

	i = 0;
	//	inicializar o start
	while (i < table->num_philo)
	{
		philo = table->philos + i;
		philo->id = i + 1;
		philo->num_meals = 0;
		philo->satisf = false;
		philo->table = table;
		philo->thread_id = table->num_philo;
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
	while(i < table->num_philo)
	{
		return (mutex_control(&table->forks[i], INIT));
		i++;
	}
	return (mutex_control(&table->write, INIT));
	return (mutex_control(&table->monitor, INIT));
}

int	data_init(t_table *table)
{
	table->end = false;
	table->ready = false;
	// depois de mallocado vamos inicializar cada garfo
	table->forks = malloc(sizeof(pthread_mutex_t) * table->num_philo);
	if (!table->forks)
		return (print_error("Malloc error on table->forks\n", NULL));
	// depois de mallocado vamos inicializar cada filosofo
	table->philos = malloc(sizeof(t_philo) * table->num_philo);
	if (!table->philos)
		return (print_error("Malloc error on table->philos\n", table));
	if (mutex_init(table) == 0)
		return (0);
	philo_init(table);
	return (1);
}
