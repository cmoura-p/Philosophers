/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 19:46:59 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/17 12:32:03 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	grab_forks(t_philo *philo)
{
	pthread_mutex_lock(philo->first_fork);
	print_log(PHILO_FFORK, philo, PURPLE);
	pthread_mutex_lock(philo->second_fork);
	print_log(PHILO_SFORK, philo, PURPLE);
}

void	eating(t_philo *philo)
{
	pthread_mutex_lock(&philo->meal_mutex);
	philo->last_meal = get_time_ms();
	philo->num_meals++;
	pthread_mutex_unlock(&philo->meal_mutex);
	print_log(PHILO_EAT, philo, YELLOW);
	ft_usleep(100);
//	ft_usleep(philo->table->time_to_eat);
	pthread_mutex_unlock(philo->first_fork);
	pthread_mutex_unlock(philo->second_fork);
}

void	sleeping(t_philo *philo)
{
	print_log(PHILO_SLEEP, philo, BLUE);
//	ft_usleep(philo->table->time_to_sleep);
	ft_usleep(100);
}

void	thinking(t_philo *philo)
{
	print_log(PHILO_THINK, philo, GREEN);
}
