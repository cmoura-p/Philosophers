/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 19:10:53 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/05 21:03:46 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
  ./philo 	 5 		 800 	 200	 200	 [5]
	av[0]	av[1]	av[2]	av[3]	av[4]	av[5]
*/

#include "philo.h"

int	main(int argc, char **argv)
{
	t_table	table;

	if (argc != 5 && argc != 6)
		error_exit("Input is Wrong\nIt must has 4 or 5 parameters");
	else
	{
//		malloc_control(sizeof(t_table));
//		1) primeira peneira, verificar a consistencia do input
		parsing_input(&table, argv);
//		2) montar a mesa - iniciar os dados
		data_init(&table);
//		3) iniciar o jantar - threads e mutex e etc
		dinner_starts(&table);
//		4) encerrar o jantar, sem leaks
//		clean_up(&table);
	}
	return (0);
}
