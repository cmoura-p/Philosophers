/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 19:46:59 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/18 10:40:02 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	grab_forks(t_philo *philo)
{
	if (!dinner_over(philo->table))
	{
		pthread_mutex_lock(philo->first_fork);
		print_log(PHILO_FFORK, philo, PURPLE);
		if (dinner_over(philo->table))
		{
			pthread_mutex_unlock(philo->first_fork);
			return ;
		}
		pthread_mutex_lock(philo->second_fork);
		print_log(PHILO_SFORK, philo, PURPLE);
		if (dinner_over(philo->table))
		{
			pthread_mutex_unlock(philo->first_fork);
			pthread_mutex_unlock(philo->second_fork);
		}
	}
}

void	eating(t_philo *philo)
{
	grab_forks(philo);
	if (!dinner_over(philo->table))
	{
		pthread_mutex_lock(&philo->table->monitor);
		philo->last_meal = get_time_ms();
		pthread_mutex_unlock(&philo->table->monitor);
		print_log(PHILO_EAT, philo, YELLOW);
		ft_usleep(philo->table->time_to_eat, philo->table);
		pthread_mutex_lock(&philo->table->monitor);
		philo->num_meals++;
		pthread_mutex_unlock(&philo->table->monitor);
		pthread_mutex_unlock(philo->first_fork);
		pthread_mutex_unlock(philo->second_fork);
	}
}

void	sleeping(t_philo *philo)
{
	if (!dinner_over(philo->table))
	{
		print_log(PHILO_SLEEP, philo, BLUE);
		ft_usleep(philo->table->time_to_sleep, philo->table);
	}
}

void	thinking(t_philo *philo)
{
	if (!dinner_over(philo->table))
		print_log(PHILO_THINK, philo, GREEN);
}

