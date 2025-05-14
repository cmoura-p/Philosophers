/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotine.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 19:46:59 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/14 22:12:23 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	grab_forks(t_philo *philo)
{
	pthread_mutex_t *low;
	pthread_mutex_t *high;

	if (philo->first_fork < philo->second_fork)
	{
		low = philo->first_fork;
		high = philo->second_fork;
	}
	else
	{
		low = philo->second_fork;
		high = philo->first_fork;
	}

	pthread_mutex_lock(low);
	print_log(PHILO_FFORK, philo, PURPLE);
	pthread_mutex_lock(high);
	print_log(PHILO_SFORK, philo, PURPLE);
}

void	eating(t_philo *philo)
{
	pthread_mutex_lock(&philo->monitor);
	philo->satisf = 1;
	philo->last_meal = get_time_ms() + philo->table->time_to_die;
	philo->num_meals++;
	print_log(PHILO_EAT, philo, YELLOW);
	pthread_mutex_unlock(&philo->monitor);
	ft_sleep(philo->table->time_to_eat);
	philo->satisf = 0;
	pthread_mutex_unlock(philo->first_fork);
	pthread_mutex_unlock(philo->second_fork);
}

void	sleeping(t_philo *philo)
{
	print_log(PHILO_SLEEP, philo, BLUE);
	ft_sleep(philo->table->time_to_sleep);
}

void	thinking(t_philo *philo)
{
//	if (!dinner_over(philo->table))
		print_log(PHILO_THINK, philo, GREEN);
}
