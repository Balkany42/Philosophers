/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   006_routine.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgrager <mgrager@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 22:55:29 by mgrager           #+#    #+#             */
/*   Updated: 2026/04/16 00:01:00 by mgrager          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	pthread_mutex_lock(&philo->base->stopsim);
	if (philo->base->stop_simulation)
	{
		pthread_mutex_unlock(&philo->base->stopsim);
		return (NULL);
	}
	pthread_mutex_unlock(&philo->base->stopsim);
	if (philo->base->number_of_philosophers == 1)
	{
		one_philosopher(philo);
		return (NULL);
	}
	philoroutine(philo);
	return (NULL);
}

void	philoroutine(t_philo *philo)
{
	while (!get_stop(philo->base))
	{
		think(philo);
		take_fork(philo);
		eat(philo);
		release_fork(philo);
		sleepp(philo);
	}
}

void	one_philosopher(t_philo *philo)
{
	print_status(philo, "has taken a fork");
	ft_usleep(philo->base->time_to_die, philo->base);
	print_status(philo, "died");
	set_stop(philo->base);
}

int	get_stop(t_base *base)
{
	int	stop;

	pthread_mutex_lock(&base->stopsim);
	stop = base->stop_simulation;
	pthread_mutex_unlock(&base->stopsim);
	return (stop);
}

void	set_stop(t_base *base)
{
	pthread_mutex_lock(&base->stopsim);
	base->stop_simulation = 1;
	pthread_mutex_unlock(&base->stopsim);
}
