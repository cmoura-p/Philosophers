/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dinner.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 22:28:12 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/13 00:27:00 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	dinner_starts(t_table *table)
{
	if (table->num_max_meals == 0)
		return ;
	if (table->num_philo == 1)
		;	// TODO
	else
	{
		threads_init(table);
		table->start = get_time_ms();
		table->ready = true;
	}
}

void	*dinner_time(void *data)
{
	t_philo	*philo;
	t_table	*table;

	philo = (t_philo *)data;
	table = philo->table;
	while (!table->ready)
		usleep(100);

//	aqui comeca a logica do jantar

	return (NULL);
}
