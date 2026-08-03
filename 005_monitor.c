/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   005_monitor.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgrager <mgrager@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 22:55:22 by mgrager           #+#    #+#             */
/*   Updated: 2026/04/15 23:11:22 by mgrager          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	*philo_monitor(void *arg)
{
	t_base			*base;
	int				i;
	long long int	now;

	base = (t_base *)arg;
	i = 0;
	while (!get_stop(base))
	{
		while (i < base->number_of_philosophers)
		{
			pthread_mutex_lock(&base->philosophers[i].last);
			now = get_timestamp() - base->philosophers[i].last_meal;
			pthread_mutex_unlock(&base->philosophers[i].last);
			if (now > base->time_to_die)
				return (set_stop(base), print_status2(&base->philosophers[i],
						"died"), NULL);
			i++;
		}
		if (base->meals_to_eat != -1)
			ft_finished_to_eat(base);
		i = 0;
		usleep(100);
	}
	return (NULL);
}

void	ft_finished_to_eat(t_base *base)
{
	int	i;

	i = 0;
	while (i < base->number_of_philosophers && base->meals_to_eat != -1)
	{
		pthread_mutex_lock(&base->philosophers[i].eaten);
		if (base->philosophers[i].meal_nbr >= base->meals_to_eat
			&& base->meals_to_eat != -1)
		{
			pthread_mutex_unlock(&base->philosophers[i].eaten);
			i++;
		}
		else
		{
			pthread_mutex_unlock(&base->philosophers[i].eaten);
			return ;
		}
	}
	if (i == base->number_of_philosophers && base->meals_to_eat != -1)
		set_stop(base);
	return ;
}
