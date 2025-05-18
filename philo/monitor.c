/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 12:33:54 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/18 14:48:36 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*monitoring(void *data)
{
	t_table	*table;
	int		i;

	table = (t_table *)data;
	while (!dinner_over(table))
	{
		i = 0;
		while (i < table->num_philo)
		{
			if (starvation(&table->philos[i]))
				break ;
			if (satisfaction(&table->philos[i]))
				break ;
			i++;
		}
		usleep(300);
	}
	return (NULL);
}

bool	starvation(t_philo *philo)
{
	long	now;

	pthread_mutex_lock(&philo->table->monitor);
	now = get_time_ms();
	if (now - philo->last_meal > philo->table->time_to_die)
	{
		philo->table->dead = true;
		print_log(PHILO_DIED, philo, RED);
		pthread_mutex_unlock(&philo->table->monitor);
		return (true);
	}
	pthread_mutex_unlock(&philo->table->monitor);
	return (false);
}

bool	satisfaction(t_philo *philo)
{
	if (philo->table->num_max_meals == -1)
		return (false);
	pthread_mutex_lock(&philo->table->monitor);
	if (philo->num_meals >= philo->table->num_max_meals)
	{
		philo->satisf = true;
		pthread_mutex_unlock(&philo->table->monitor);
	}
	else
		pthread_mutex_unlock(&philo->table->monitor);
	if (allsatisfied(philo->table))
		return (true);
	return (false);
}

bool	allsatisfied(t_table *table)
{
	int		i;
	bool	allsatisf;

	i = 0;
	allsatisf = true;
	while (i < table->num_philo)
	{
		if (!table->philos[i].satisf)
			allsatisf = false;
		i++;
	}
	if (allsatisf)
	{
		pthread_mutex_lock(&table->monitor);
		table->done = true;
		pthread_mutex_unlock(&table->monitor);
		return (true);
	}
	return (false);
}
