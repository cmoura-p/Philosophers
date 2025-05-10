/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 22:02:39 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/05 21:14:45 by cmoura-p         ###   ########.fr       */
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
	else if (*str == '-')
		error_exit("Wrong negative number\nTry again");
	if (*str < 48 || *str > 57)
		error_exit("Missing a digit\nOnly numbers are allowed");
	number = str;
	while (ft_isdigit(*str++))
		len++;
	if (len > 10)
		error_exit("Input number is bigger than INT_MAX");
	return (number);
}
static long	ft_atol(const char *str)
{
	long	num;

	num = 0;
	str = check_input(str);
	while (ft_isdigit(*str))
		num = (num * 10) + (*str++ - 48);
	if (num > INT_MAX)
		error_exit("Input number is bigger than INT_MAX");
	return (num);
}

void	parsing_input(t_table *table, char **av)
{
	table->num_philo = ft_atol(av[1]);
	table->time_to_die = ft_atol(av[2]) * 1000L;
	table->time_to_eat = ft_atol(av[3]) * 1000L;
	table->time_to_sleep = ft_atol(av[4]) * 1000L;
	if (av[5])
		table->num_meals = ft_atol(av[5]);
	else
		table->num_meals = -1;
	if (table->time_to_die < 60000L
		|| table->time_to_eat < 60000L
		|| table->time_to_sleep < 60000L)
		error_exit("Timestamps must be longer than 60ms\nTry again");
	return ;
}
