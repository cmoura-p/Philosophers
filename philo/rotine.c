/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotine.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 19:46:59 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/14 00:26:08 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	grab_forks(t_philo *philo)
{
	pthread_mutex_lock(philo->first_fork);
	print_log(PHILO_FFORK, philo, YELLOW);
	pthread_mutex_lock(philo->second_fork);
	print_log(PHILO_SFORK, philo, YELLOW);
}

void	sleeping(t_philo *philo)
{
	pthread_mutex_unlock(philo->first_fork);
	pthread_mutex_unlock(philo->second_fork);
	print_log(PHILO_SLEEP, philo, BLUE);
	ft_sleep(philo->table->time_to_sleep);
}

void	eating(t_philo *philo)
{
	grab_forks(philo);
	pthread_mutex_lock(&philo->monitor);
	philo->satisf = 1;
	philo->last_meal = get_time_ms() + philo->table->time_to_die;
	print_log(PHILO_EAT, philo, GREEN);
	philo->num_meals++;
	pthread_mutex_unlock(&philo->monitor);
	ft_sleep(philo->table->time_to_eat);
	philo->satisf = 0;
	sleeping(philo);
}

