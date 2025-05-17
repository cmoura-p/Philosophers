/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dinner.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 22:28:12 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/17 12:00:02 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	dinner_starts(t_table *table)
{
	threads_init(table);
	if (pthread_create(&table->monitoring, NULL, monitoring, \
		(void *)table) != 0)
		return (print_error("Couldn't CREATE thread", table));
	threads_join(table);
	return (1);
}

int	dinner_over(t_table *table)
{
	if (table->dead || table->done)
		return (1);
	return (0);
}

void	*philo_routine(void *data)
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
	pthread_join(table->monitoring, NULL);
}
