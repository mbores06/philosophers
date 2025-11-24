/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbores <mbores@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 13:32:25 by mbores            #+#    #+#             */
/*   Updated: 2025/11/17 15:48:10 by mbores           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/time.h>
# include <pthread.h>
# include <string.h>

typedef struct s_data
{
	int				philo_nb;
	int				eat_nb;
	long			time_die;
	long			time_eat;
	long			time_sleep;
	long			start_time;
	pthread_mutex_t	*forks;
	pthread_mutex_t	meal_mutex;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	stop_mutex;
	int				stop;
	struct s_philo	*philos;
}					t_data;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long			last_meal_time;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_data			*data;
}					t_philo;

// utils.c
int					ft_atoi(const char *nptr);
long				ft_atol(const char *nptr);
long				current_time_ms(void);
void				ft_usleep(long duration);

// init.c
void				init_var(int argc, char **argv, t_data *data);

// philosopher.c
void				print_philo_msg(char *msg, t_philo *philo);
void				*philosopher(void *arg);

// monitor.c
void				*monitor(void *arg);
int					is_simulation_stopped(t_data *data);
void				stop_simulation(t_data *data);

#endif