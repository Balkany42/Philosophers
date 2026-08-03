/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgrager <mgrager@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 22:56:02 by mgrager           #+#    #+#             */
/*   Updated: 2026/04/16 00:00:48 by mgrager          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_base	t_base;

typedef struct s_philosophers
{
	int					id;
	int					left_fork;
	int					right_fork;
	long long int		last_meal;
	long long int		meal_nbr;

	pthread_t			number;
	pthread_mutex_t		eaten;
	pthread_mutex_t		last;
	t_base				*base;
}						t_philo;

typedef struct s_base
{
	long long int		number_of_philosophers;
	long long int		time_to_die;
	long long int		time_to_eat;
	long long int		time_to_sleep;
	long long int		time_start;
	int					stop_simulation;
	long long int		meals_to_eat;

	pthread_t			monitor;
	t_philo				*philosophers;
	pthread_mutex_t		*forks;
	pthread_mutex_t		print;
	pthread_mutex_t		stopsim;
}						t_base;

int						check_args(char **argv);
void					init_args(t_base *base, char **argv);
int						init_philosophers(t_base *base);
int						init_threads(t_base *base);
void					join_threads(t_base *base);
void					join_created_philos(t_base *base, int count);
int						init_forks(t_base *base);
int						init_print(t_base *base);
int						init_philo_mutexes(t_base *base);
void					*philo_monitor(void *arg);
void					ft_finished_to_eat(t_base *base);
void					*philo_routine(void *arg);
void					philoroutine(t_philo *philo);
void					one_philosopher(t_philo *philo);
int						get_stop(t_base *base);
void					set_stop(t_base *base);
void					think(t_philo *philo);
void					take_fork(t_philo *philo);
void					eat(t_philo *philo);
void					release_fork(t_philo *philo);
void					sleepp(t_philo *philo);
void					ft_free_all(t_base *base);
int						ft_strlen(char *str);
long long int			ft_atoi(char *str);
void					print_status(t_philo *philo, char *msg);
void					ft_usleep(long long time, t_base *base);
long long int			get_timestamp(void);
void					print_status2(t_philo *philo, char *msg);

#endif
