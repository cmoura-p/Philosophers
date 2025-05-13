/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   controls.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 19:39:16 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/13 01:41:22 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	mutex_control(pthread_mutex_t *mutex, t_action action)
{
	if (action == LOCK)
		if (pthread_mutex_lock(mutex) != 0)
			return (print_error("Couldn't LOCK mutex", NULL));
	if (action == UNLOCK)
		if (pthread_mutex_unlock(mutex) != 0)
			return (print_error("Couldn't UNLOCK mutex", NULL));
	if (action == INIT)
		if (pthread_mutex_init(mutex, NULL) != 0)
			return (print_error("Couldn't INIT mutex", NULL));
	if (action == DESTROY)
		if (pthread_mutex_destroy(mutex) != 0)
			return (print_error("Couldn't DESTROY mutex", NULL));
	return (1);
}

int	thread_control(pthread_t *thread, void *(*func)(void *),
			void *data, t_action action)
{
	if (action == CREATE)
		if (pthread_create(thread, NULL, func, data) != 0)
			return (print_error("Couldn't CREATE thread", NULL));
	if (action == JOIN)
		if (pthread_join(*thread, NULL) != 0)
			return (print_error("Couldn't JOIN thread", NULL));
	if (action == DETACH)
		if (pthread_detach(*thread) != 0)
			return (print_error("Couldn't DETACH thread", NULL));
	return (1);
}

