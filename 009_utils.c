/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   009_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgrager <mgrager@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 22:55:55 by mgrager           #+#    #+#             */
/*   Updated: 2026/04/16 00:05:51 by mgrager          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

long long int	ft_atoi(char *str)
{
	int				i;
	long long int	result;

	i = 0;
	result = 0;
	while (str[i])
	{
		result = result * 10 + (str[i] - '0');
		i++;
	}
	return (result);
}

void	print_status(t_philo *philo, char *msg)
{
	long long	now;

	pthread_mutex_lock(&philo->base->print);
	if (!get_stop(philo->base))
	{
		now = get_timestamp() - philo->base->time_start;
		printf("%lld %d %s\n", now, philo->id, msg);
	}
	pthread_mutex_unlock(&philo->base->print);
}

void	ft_usleep(long long time, t_base *base)
{
	long long	start;

	start = get_timestamp();
	while (get_timestamp() - start < time)
	{
		if (base->stop_simulation)
			return ;
		usleep(100);
	}
}

long long int	get_timestamp(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}
