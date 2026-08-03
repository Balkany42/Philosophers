/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   003_init_args.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgrager <mgrager@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 22:55:05 by mgrager           #+#    #+#             */
/*   Updated: 2026/04/15 23:45:16 by mgrager          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	init_args(t_base *base, char **argv)
{
	base->number_of_philosophers = ft_atoi(argv[1]);
	base->time_to_die = ft_atoi(argv[2]);
	base->time_to_eat = ft_atoi(argv[3]);
	base->time_to_sleep = ft_atoi(argv[4]);
	base->time_start = get_timestamp();
	base->stop_simulation = 0;
	if (argv[5])
		base->meals_to_eat = ft_atoi(argv[5]);
	else
		base->meals_to_eat = -1;
}

int	init_philosophers(t_base *base)
{
	int	i;

	base->philosophers = malloc(sizeof(t_philo) * base->number_of_philosophers);
	if (!base->philosophers)
		return (1);
	i = 0;
	while (i < base->number_of_philosophers)
	{
		base->philosophers[i].id = i + 1;
		base->philosophers[i].left_fork = i;
		base->philosophers[i].right_fork = (i + 1)
			% base->number_of_philosophers;
		base->philosophers[i].last_meal = get_timestamp();
		base->philosophers[i].base = base;
		base->philosophers[i].meal_nbr = 0;
		i++;
	}
	return (0);
}

int	init_threads(t_base *base)
{
	int	i;

	i = 0;
	while (i < base->number_of_philosophers)
	{
		if (pthread_create(&base->philosophers[i].number, NULL, philo_routine,
				&base->philosophers[i]) != 0)
		{
			set_stop(base);
			join_created_philos(base, i);
			return (1);
		}
		i++;
	}
	if (pthread_create(&base->monitor, NULL, philo_monitor, base) != 0)
	{
		set_stop(base);
		join_created_philos(base, base->number_of_philosophers);
		return (1);
	}
	return (0);
}

void	join_threads(t_base *base)
{
	int	i;

	i = 0;
	pthread_join(base->monitor, NULL);
	while (i < base->number_of_philosophers)
	{
		pthread_join(base->philosophers[i].number, NULL);
		i++;
	}
}

void	join_created_philos(t_base *base, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_join(base->philosophers[i].number, NULL);
		i++;
	}
}
