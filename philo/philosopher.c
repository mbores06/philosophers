/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbores <mbores@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 16:24:35 by mbores            #+#    #+#             */
/*   Updated: 2025/11/17 15:28:04 by mbores           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_philo_msg(char *msg, t_philo *philo)
{
	if (is_simulation_stopped(philo->data))
		return ;
	pthread_mutex_lock(&philo->data->print_mutex);
	printf("%ld %d %s\n", current_time_ms() - philo->data->start_time,
		philo->id, msg);
	pthread_mutex_unlock(&philo->data->print_mutex);
}

static int	if_one_philo(t_philo *philo)
{
	if (philo->data->philo_nb == 1)
	{
		pthread_mutex_lock(philo->left_fork);
		print_philo_msg("has taken a fork", philo);
		while (!is_simulation_stopped(philo->data))
			usleep(1000);
		pthread_mutex_unlock(philo->left_fork);
		return (1);
	}
	return (0);
}

void	drop_forks(t_philo *philo)
{
	if (is_simulation_stopped(philo->data))
	{
		pthread_mutex_unlock(philo->left_fork);
		pthread_mutex_unlock(philo->right_fork);
		return ;
	}
	pthread_mutex_lock(&philo->data->meal_mutex);
	philo->last_meal_time = current_time_ms();
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->data->meal_mutex);
	ft_usleep(philo->data->time_eat);
	if (is_simulation_stopped(philo->data))
	{
		pthread_mutex_unlock(philo->left_fork);
		pthread_mutex_unlock(philo->right_fork);
		return ;
	}
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}

static int	handle_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->right_fork);
		print_philo_msg("has taken a fork", philo);
		pthread_mutex_lock(philo->left_fork);
		print_philo_msg("has taken a fork", philo);
	}
	else
	{
		pthread_mutex_lock(philo->left_fork);
		print_philo_msg("has taken a fork", philo);
		pthread_mutex_lock(philo->right_fork);
		print_philo_msg("has taken a fork", philo);
	}
	if (is_simulation_stopped(philo->data))
	{
		pthread_mutex_unlock(philo->left_fork);
		pthread_mutex_unlock(philo->right_fork);
		return (0);
	}
	return (1);
}

void	*philosopher(void *arg)
{
	t_philo			*philo;

	philo = (t_philo *)arg;
	if (if_one_philo(philo))
		return (NULL);
	while (!is_simulation_stopped(philo->data))
	{
		if (!handle_forks(philo))
			return (NULL);
		print_philo_msg("is eating", philo);
		drop_forks(philo);
		if (philo->meals_eaten == philo->data->eat_nb
			|| is_simulation_stopped(philo->data))
			return (NULL);
		print_philo_msg("is sleeping", philo);
		if (is_simulation_stopped(philo->data))
			return (NULL);
		ft_usleep(philo->data->time_sleep);
		if (is_simulation_stopped(philo->data))
			return (NULL);
		print_philo_msg("is thinking", philo);
	}
	return (NULL);
}
