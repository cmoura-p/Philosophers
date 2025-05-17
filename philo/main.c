/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 19:10:53 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/16 23:10:54 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
	./philo		5	800		200		200		[5]
	av[0]	av[1]	av[2]	av[3]	av[4]	av[5]
*/

#include "philo.h"

static int	only_one(t_table *table)
{
	printf("%u %d The only one is thinking\n", 0, 1);
	printf("%lu %d Philosopher has died\n", table->time_to_die, 1);
	return (0);
}

int	main(int argc, char **argv)
{
	t_table	table;

	if (argc != 5 && argc != 6)
		printf("Input is wrong\nIt must has 4 or 5 parameters\n");
	else
	{
		if (!parsing_input(&table, argv))
			return (0);
		if (table.num_philo == 1)
			return (only_one(&table));
		if (data_init(&table))
		{
			if (dinner_starts(&table))
				dinner_ends(&table);
		}
	}
	return (0);
}
