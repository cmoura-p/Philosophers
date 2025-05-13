/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 22:03:28 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/13 00:43:37 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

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
		print_error("Missing a digit\nOnly numbers are allowed", NULL);
		return (false);
	}
	return (true);
}

bool	negative(char c)
{
	if (c == '-')
	{
		print_error("Negative number is not allowed", NULL);
		return (true);
	}
	return (false);
}

