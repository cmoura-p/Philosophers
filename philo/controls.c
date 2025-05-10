/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   controls.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 19:39:16 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/05/05 21:46:04 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*malloc_control(size_t bytes)
{
	void	*malloc_var;

	malloc_var = malloc(bytes);
	if (!malloc_var)
		error_exit("Problem with malloc");
	return (malloc_var);
}
/*
	init
	destroy
	lock
	unlock
*/
void	mutex_control(pthread_mutex_t *mutex, t_action action)
{
	if (action == LOCK)
		check_pthread(pthread_mutex_lock(mutex));
	else if (action == UNLOCK)
		check_pthread(pthread_mutex_unlock(mutex));
	else if (action == INIT)
		check_pthread(pthread_mutex_init(mutex, NULL));
	else if (action == DESTROY)
		check_pthread(pthread_mutex_destroy(mutex));
	else
	{
		// aqui preciso de free pois ja aloquei table->forks
		error_exit("Wrong MUTEX action");
	}
}

/*
	create
	join
	detach
*/
void	thread_control(pthread_t *thread, void *(*func)(void *),
			void *data, t_action action)
{
	if (action == CREATE)
		check_pthread(pthread_create(thread, NULL, func, data));
	else if (action == JOIN)
		check_pthread(pthread_join(*thread, NULL));
	else if (action == DETACH)
		check_pthread(pthread_detach(*thread));
	else
		error_exit("Wrong THREAD action");
}

