/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   004_init_mutex.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgrager <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 22:55:15 by mgrager           #+#    #+#             */
/*   Updated: 2026/04/15 23:00:31 by mgrager          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	init_forks(t_base *base)
{
	int	i;
	int	j;

	base->forks = malloc(sizeof(pthread_mutex_t)
			* base->number_of_philosophers);
	if (!base->forks)
		return (1);
	i = 0;
	j = 0;
	while (i < base->number_of_philosophers)
	{
		if (pthread_mutex_init(&base->forks[i], NULL) != 0)
		{
			while (j < i)
			{
				pthread_mutex_destroy(&base->forks[j]);
				j++;
			}
			free(base->forks);
			return (1);
		}
		i++;
	}
	return (0);
}

int	init_print(t_base *base)
{
	if (pthread_mutex_init(&base->print, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&base->stopsim, NULL) != 0)
	{
		pthread_mutex_destroy(&base->print);
		return (1);
	}
	return (0);
}

int	init_philo_mutexes(t_base *base)
{
	int	i;

	i = 0;
	while (i < base->number_of_philosophers)
	{
		if (pthread_mutex_init(&base->philosophers[i].last, NULL) != 0
			|| pthread_mutex_init(&base->philosophers[i].eaten, NULL) != 0)
		{
			while (--i >= 0)
			{
				pthread_mutex_destroy(&base->philosophers[i].last);
				pthread_mutex_destroy(&base->philosophers[i].eaten);
			}
			return (1);
		}
		i++;
	}
	return (0);
}
