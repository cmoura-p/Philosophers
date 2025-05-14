/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dinner.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 22:28:12 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/14 21:46:53 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	dinner_starts(t_table *table)
{
	if (table->num_max_meals == 0)
		return ;
	threads_init(table);
	table->start = get_time_ms();
	table->dead = false;
	table->done = false;
	threads_join(table);
}

int	dinner_over(t_table *table)
{
	pthread_mutex_lock(&table->monitor);
	if (table->dead || table->done)
	{
		pthread_mutex_unlock(&table->monitor);
		return (1);
	}
	pthread_mutex_unlock(&table->monitor);
	return (0);
}


void	*philo_rotine(void *data)
{
	t_philo	*philos;

	philos = (t_philo *)data;
	if (philos->id % 2 == 0)
		usleep(1000);
	while (!dinner_over(philos->table))
	{
		grab_forks(philos);
		eating(philos);
		sleeping(philos);
		thinking(philos);
		usleep(200);
	}
	return (NULL);
}

void	threads_join(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->num_philo)
	{
		pthread_join(table->philos[i].thread_id, NULL);
		i++;
	}
}

