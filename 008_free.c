/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   008_free.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgrager <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 22:55:45 by mgrager           #+#    #+#             */
/*   Updated: 2026/04/15 23:03:37 by mgrager          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	ft_free_all(t_base *base)
{
	int	i;

	i = 0;
	while (i < base->number_of_philosophers)
	{
		pthread_mutex_destroy(&base->philosophers[i].eaten);
		pthread_mutex_destroy(&base->philosophers[i].last);
		pthread_mutex_destroy(&base->forks[i]);
		i++;
	}
	free(base->forks);
	pthread_mutex_destroy(&base->print);
	pthread_mutex_destroy(&base->stopsim);
	free(base->philosophers);
}

void	print_status2(t_philo *philo, char *msg)
{
	long long	now;

	pthread_mutex_lock(&philo->base->print);
	now = get_timestamp() - philo->base->time_start;
	printf("%lld %d %s\n", now, philo->id, msg);
	pthread_mutex_unlock(&philo->base->print);
}
