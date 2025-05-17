/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clear.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 22:31:58 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/16 22:10:04 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	free_to_exit(t_table *table)
{
	if (table->forks)
		free(table->forks);
	if (table->philos)
		free(table->philos);
}

void	clean_exit(t_table *table)
{
	int	i;

	i = 0;
	while (i <= table->num_thread_c)
	{
		pthread_join(table->philos[i].thread_id, NULL);
		i++;
	}
	i = 0;
	while (i <= table->forks_init)
	{
		pthread_mutex_destroy(&table->forks[i]);
		i++;
	}
	if (table->write_init)
		pthread_mutex_destroy(&table->writemtx);
	if (table->monitor_init)
		pthread_mutex_destroy(&table->monitor);
	free_to_exit(table);
}

void	dinner_ends(t_table *table)
{
	int	i;

	i = 0;
	while (i <= table->num_philo)
	{
		pthread_mutex_destroy(&table->forks[i]);
		i++;
	}
	if (table->write_init)
		pthread_mutex_destroy(&table->writemtx);
	if (table->monitor_init)
		pthread_mutex_destroy(&table->monitor);
	free_to_exit(table);
}
