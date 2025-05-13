/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 22:02:39 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/13 11:40:16 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
  ./philo 	 5 		 800 	 200	 200	 [5]
	av[0]	av[1]	av[2]	av[3]	av[4]	av[5]

	1) tem que ser numero inteiro (ft_atoi)
	2) timestamps > 60ms
	3) args !> INT_MAX

*/

#include "philo.h"

static int	ft_isdigit(char c)
{
	if (c >= 48 && c <= 57)
		return (1);
	return (0);
}

static const char	*check_input(const char *str)
{
	int			len;
	const char	*number;

	len = 0;
	while ((*str && (*str >= 9 && *str <= 13)) || *str == ' ')
		str++;
	if (*str == '+')
		str++;
	if (negative(*str))
		return (NULL);
	if (isnum(*str))
	{
		number = str;
		while (ft_isdigit(*str++))
			len++;
		if (len > 10)
		{
			print_error("Input number is bigger than INT_MAX", NULL);
			number = NULL;
		}
	}
	else
		number = NULL;
	return (number);
}

static long	ft_atol(const char *str)
{
	long	num;

	num = 0;
	str = check_input(str);
	if (!str)
		return (-2);
	while (ft_isdigit(*str))
		num = (num * 10) + (*str++ - 48);
	if (num > INT_MAX)
	{
		print_error("Input number is bigger than INT_MAX", NULL);
		num = -2;
	}
	return (num);
}

int	parsing_input(t_table *table, char **av)
{
	table->num_philo = ft_atol(av[1]);
	table->time_to_die = ft_atol(av[2]) * 1000L;
	table->time_to_eat = ft_atol(av[3]) * 1000L;
	table->time_to_sleep = ft_atol(av[4]) * 1000L;
	if (av[5])
		table->num_max_meals = ft_atol(av[5]);
	else
		table->num_max_meals = -1;
	if (table->num_philo <= 0)
		return (print_error("Wrong number of philosophers", NULL));
	if (table->time_to_die <= 0 || table->time_to_eat <= 0 || \
		table->time_to_sleep <= 0 || table->num_max_meals == -2)
		return (0);
	if (table->time_to_die < 60000L
		|| table->time_to_eat < 60000L
		|| table->time_to_sleep < 60000L)
	{
		print_error("WARNING!! Timestamps < 60ms", NULL);
	}
	return (1);
}
