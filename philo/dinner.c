/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dinner.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 22:28:12 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/14 00:25:32 by cmoura-p         ###   ########.fr       */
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
}

//void	*philo_rotine(void)
void	*philo_rotine(void *data)
{
//	aqui tenho que fazer toda a logica do jantar
	t_table	*table;
	t_philo	*philo;

	philo = (t_philo *)data;
	table = philo->table;
	while (!table->dead)
		usleep(100);
	return (NULL);
}
