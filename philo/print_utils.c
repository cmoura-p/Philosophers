/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prints.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 00:17:20 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/13 01:06:22 by cmoura-p         ###   ########.fr       */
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
