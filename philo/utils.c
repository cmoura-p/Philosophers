/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 22:03:28 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/18 09:46:27 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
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

int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s1[i] || s2[i])
	{
		if (s1[i] > s2[i])
			return (1);
		else if (s1[i] < s2[i])
			return (-1);
		i++;
	}
	return (0);
}

void	ft_usleep(int time, t_table *table)
{
	long long start;

	//(void)table;
	start = get_time_ms();
	while((get_time_ms() - start < time) && !dinner_over(table))
		usleep(50);
}
