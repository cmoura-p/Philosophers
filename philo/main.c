/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 19:10:53 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/11 18:34:53 by cmoura-p         ###   ########.fr       */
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
		printf("Input is Wrong\nIt must has 4 or 5 parameters\n");
	else
	{
		if (parsing_input(&table, argv)) 	// 		1) primeira peneira, verificar a consistencia do input
		{
			printf("Passou no parsing!!!\n");
			if (data_init(&table))  		//		2) montar a mesa - iniciar os dados
			{
				printf("Passou no data_init!!!\n");
//				dinner_starts(&table);		//		3) iniciar o jantar - threads e mutex e etc
//				4) encerrar o jantar, sem leaks
//				clean_up(&table);
			}
		}
	}
	return (0);
}
