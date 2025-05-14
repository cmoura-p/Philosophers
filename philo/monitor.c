/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 12:33:54 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/14 14:14:38 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void *monitoring(void *data)
{
	t_table *table;
	int i;

	table  = (t_table *)data;
	while (!dinner_over(table))
	{
		i = 0;
		while (i < table->num_philo)
		{
			pthread_mutex_lock(&table->philos[i].meal_mutex);  // proteger last_meal
			if (get_time_ms() - table->philos[i].last_meal > table->time_to_die)
			{
				pthread_mutex_unlock(&table->philos[i].meal_mutex);
				print_log("died", &table->philos[i], WHITE);
				pthread_mutex_lock(&table->monitor);
				table->done = 1;
				pthread_mutex_unlock(&table->monitor);
				return (NULL);
			}
			pthread_mutex_unlock(&table->philos[i].meal_mutex);
			i++;
		}
		usleep(1000);  // evita busy loop
	}
	return (NULL);
}

