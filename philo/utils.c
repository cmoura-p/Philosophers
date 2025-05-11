/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 22:03:28 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/11 18:15:04 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	check_pthread(int status)
{
	if (status == 0)
		return ;
	else
		error_exit("Problems executing pthread");
}

void	error_exit(const char *error)
{
	printf("%s\n", error);
	exit (EXIT_FAILURE);
}

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000L);
}

bool	isnum(char c)
{
	if (c < 48 || c > 57)
	{
		printf("Missing a digit\nOnly numbers are allowed\n");
		return (false);
	}
	return (true);
}

bool	negative(char c)
{
	if (c == '-')
	{
		printf("Negative number is not allowed\n");
		return (true);
	}
	return (false);
}

