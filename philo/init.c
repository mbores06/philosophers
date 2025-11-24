/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbores <mbores@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 13:48:46 by mbores            #+#    #+#             */
/*   Updated: 2025/11/17 13:23:25 by mbores           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	new_philo(int i, t_data *data, t_philo *philo)
{
	philo->id = i;
	philo->meals_eaten = 0;
	philo->last_meal_time = 0;
	philo->left_fork = &data->forks[i];
	philo->right_fork = &data->forks[(i + 1) % data->philo_nb];
	philo->data = data;
}

void	init_var(int argc, char **argv, t_data *data)
{
	int	i;

	data->stop = 0;
	pthread_mutex_init(&data->meal_mutex, NULL);
	pthread_mutex_init(&data->stop_mutex, NULL);
	pthread_mutex_init(&data->print_mutex, NULL);
	data->philo_nb = ft_atoi(argv[1]);
	data->time_die = ft_atol(argv[2]);
	data->time_eat = ft_atol(argv[3]);
	data->time_sleep = ft_atol(argv[4]);
	if (argc == 6)
		data->eat_nb = ft_atoi(argv[5]);
	else
		data->eat_nb = -1;
	data->philos = malloc(sizeof(t_philo) * data->philo_nb);
	data->forks = malloc(sizeof(pthread_mutex_t) * data->philo_nb);
	i = 0;
	while (i < data->philo_nb)
		pthread_mutex_init(&data->forks[i++], NULL);
	i = 0;
	while (i < data->philo_nb)
	{
		new_philo(i, data, &data->philos[i]);
		i++;
	}
}
