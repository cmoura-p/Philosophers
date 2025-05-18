/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 00:17:20 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/18 15:55:59 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	print_error(const char *message, t_table *table)
{
	printf("%s\n", message);
	if (table)
		clean_exit(table);
	return (0);
}

/* void	print_log(char *status, t_philo *philo, char *color)
{
	long	time;

	pthread_mutex_lock(&philo->table->writemtx);
	time = get_time_ms() - philo->table->start;
	if (ft_strcmp(PHILO_DIED, status) == 0)
	{
		printf("%s%lu %d %s", color, time, philo->id, status);
		philo->table->dead = true;
		pthread_mutex_unlock(&philo->table->writemtx);
	}
	else
	{
		pthread_mutex_lock(&philo->table->writemtx);
		printf("%s%lu %d %s\n", color, time, philo->id, status);
		pthread_mutex_unlock(&philo->table->writemtx);
	}
}
 */
void	print_log(char *status, t_philo *philo)
{
	long	time;

	pthread_mutex_lock(&philo->table->writemtx);
	time = get_time_ms() - philo->table->start;
	if (ft_strcmp(PHILO_DIED, status) == 0)
	{
		printf("%lu %d %s", time, philo->id, status);
		philo->table->dead = true;
	}
	if (!philo->table->dead)
		printf("%lu %d %s\n", time, philo->id, status);
	pthread_mutex_unlock(&philo->table->writemtx);
}
