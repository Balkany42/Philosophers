/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   001_main.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgrager <mgrager@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 22:54:34 by mgrager           #+#    #+#             */
/*   Updated: 2026/04/16 00:07:04 by mgrager          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	main(int argc, char **argv)
{
	t_base	base;

	if (argc != 5 && argc != 6)
		return (printf("Incorrect number of arguments\n"));
	if (!check_args(argv))
		return (printf("Incorrect arguments detected\n"));
	init_args(&base, argv);
	if (init_print(&base))
		return (0);
	if (init_philosophers(&base))
		return (pthread_mutex_destroy(&base.print),
			pthread_mutex_destroy(&base.stopsim), 0);
	if (init_forks(&base))
		return (free(base.philosophers), pthread_mutex_destroy(&base.print),
			pthread_mutex_destroy(&base.stopsim), 0);
	if (init_philo_mutexes(&base))
		return (free(base.forks), free(base.philosophers),
			pthread_mutex_destroy(&base.print),
			pthread_mutex_destroy(&base.stopsim), 0);
	if (init_threads(&base))
		return (ft_free_all(&base), 0);
	join_threads(&base);
	ft_free_all(&base);
	return (0);
}
