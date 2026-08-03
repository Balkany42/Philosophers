/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   007_routine_2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgrager <mgrager@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 22:55:36 by mgrager           #+#    #+#             */
/*   Updated: 2026/04/16 00:00:23 by mgrager          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	think(t_philo *philo)
{
	print_status(philo, "is thinking");
}

void	take_fork(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(&philo->base->forks[philo->left_fork]);
		print_status(philo, "has taken a fork");
		pthread_mutex_lock(&philo->base->forks[philo->right_fork]);
		print_status(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(&philo->base->forks[philo->right_fork]);
		print_status(philo, "has taken a fork");
		pthread_mutex_lock(&philo->base->forks[philo->left_fork]);
		print_status(philo, "has taken a fork");
	}
}

void	eat(t_philo *philo)
{
	print_status(philo, "is eating");
	pthread_mutex_lock(&philo->last);
	philo->last_meal = get_timestamp();
	pthread_mutex_unlock(&philo->last);
	pthread_mutex_lock(&philo->eaten);
	philo->meal_nbr++;
	pthread_mutex_unlock(&philo->eaten);
	ft_usleep(philo->base->time_to_eat, philo->base);
}

void	release_fork(t_philo *philo)
{
	pthread_mutex_unlock(&philo->base->forks[philo->left_fork]);
	pthread_mutex_unlock(&philo->base->forks[philo->right_fork]);
}

void	sleepp(t_philo *philo)
{
	print_status(philo, "is sleeping");
	ft_usleep(philo->base->time_to_sleep, philo->base);
}
