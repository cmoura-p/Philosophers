/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 12:33:54 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/17 18:14:58 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*monitoring(void *data)
{
	t_table	*table;
	int		i;
	bool	allsatisf;

	table = (t_table *)data;
	while (!dinner_over(table))
	{
		i = 0;
		allsatisf = true;
		while (i < table->num_philo)
		{
			starvation(table->philos);
			satisfaction(&table->philos[i]);
			if (!table->philos[i].satisf)
				allsatisf = false;
			if (allsatisf)
			{
				pthread_mutex_lock(&table->monitor);
				table->done = true;
				pthread_mutex_unlock(&table->monitor);
			}
			i++;
		}
		usleep(1000);
	}
	return (NULL);
}

void	satisfaction(t_philo *philo)
{
	int		i;

	i = 0;
	if (philo->table->num_max_meals == -1)
		return ;
	pthread_mutex_lock(&philo->meal_mutex);
	if (philo->num_meals >= philo->table->num_max_meals)
		philo->satisf = true;
	pthread_mutex_unlock(&philo->meal_mutex);
}

void	starvation(t_philo *philo)
{
	long	now;

	now = get_time_ms();
	pthread_mutex_lock(&philo->meal_mutex);
	if (now - philo->last_meal >= philo->table->time_to_die)
	{
		pthread_mutex_lock(&philo->table->monitor);
		philo->table->dead = true;
		pthread_mutex_unlock(&philo->table->monitor);
		print_log(PHILO_DIED, philo, RED);
	}
	pthread_mutex_unlock(&philo->meal_mutex);
}
