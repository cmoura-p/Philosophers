/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 19:10:53 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/17 20:12:22 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
	./philo		5	800		200		200		[5]
	av[0]	av[1]	av[2]	av[3]	av[4]	av[5]
*/

#include "philo.h"

static int	only_one(t_table *table)
{
	print_log(PHILO_FFORK, table->philos, PURPLE);
	ft_usleep(table->time_to_die, table);
	print_log(PHILO_DIED, table->philos, PURPLE);
	clean_exit(table);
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
		if (data_init(&table))
		{
			if (table.num_philo == 1)
				return (only_one(&table));
			if (dinner_starts(&table))
				dinner_ends(&table);
		}
	}
	return (0);
}
