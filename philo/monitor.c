/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbores <mbores@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 15:10:29 by mbores            #+#    #+#             */
/*   Updated: 2025/11/24 12:33:16 by mbores           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	all_full(t_data *data)
{
	int		i;
	int		is_full;
	t_philo	*philo;

	i = 0;
	is_full = 0;
	while (i < data->philo_nb)
	{
		philo = &data->philos[i++];
		pthread_mutex_lock(&data->meal_mutex);
		if (philo->meals_eaten == data->eat_nb)
			is_full++;
		pthread_mutex_unlock(&data->meal_mutex);
	}
	if (is_full == data->philo_nb)
	{
		stop_simulation(data);
		return (1);
	}
	return (0);
}

static int	philo_died(t_data *data)
{
	t_philo	*philo;
	int		i;

	i = 0;
	while (i < data->philo_nb)
	{
		philo = &data->philos[i++];
		pthread_mutex_lock(&data->meal_mutex);
		if (data->eat_nb != -1 && philo->meals_eaten >= data->eat_nb)
		{
			pthread_mutex_unlock(&data->meal_mutex);
			i++;
			continue ;
		}
		if (current_time_ms() - philo->last_meal_time - 2 > data->time_die)
		{
			pthread_mutex_unlock(&data->meal_mutex);
			print_philo_msg("died", philo);
			stop_simulation(data);
			return (1);
		}
		pthread_mutex_unlock(&data->meal_mutex);
		i++;
	}
	return (0);
}

void	*monitor(void *arg)
{
	t_data	*data;

	data = (t_data *)arg;
	while (!is_simulation_stopped(data))
	{
		if (all_full(data) || philo_died(data))
			return (NULL);
	}
	return (NULL);
}

int	is_simulation_stopped(t_data *data)
{
	int	ret;

	pthread_mutex_lock(&data->stop_mutex);
	ret = data->stop;
	pthread_mutex_unlock(&data->stop_mutex);
	return (ret);
}

void	stop_simulation(t_data *data)
{
	pthread_mutex_lock(&data->stop_mutex);
	data->stop = 1;
	pthread_mutex_unlock(&data->stop_mutex);
}
