/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbores <mbores@student.42nice.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 13:41:00 by mbores            #+#    #+#             */
/*   Updated: 2025/11/17 15:46:31 by mbores           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	free_and_destroy(t_data *data)
{
	int	i;

	pthread_mutex_destroy(&data->stop_mutex);
	pthread_mutex_destroy(&data->print_mutex);
	i = 0;
	if (data->philo_nb > 0)
	{
		while (i < data->philo_nb)
			pthread_mutex_destroy(&data->forks[i++]);
	}
	free(data->forks);
	free(data->philos);
	free(data);
}

static int	check_args(int argc, char **argv)
{
	if (argc > 6)
	{
		printf("Error : Too many arguments.\n");
		return (0);
	}
	if (argc < 5)
	{
		printf("Error : Too few arguments.\n");
		return (0);
	}
	if (ft_atoi(argv[1]) < 0 || ft_atol(argv[2]) < 0
		|| ft_atol(argv[3]) < 0 || ft_atol(argv[4]) < 0)
	{
		printf("Error : No negative argument.\n");
		return (0);
	}
	if (argc == 6)
	{
		if (ft_atoi(argv[5]) < 0)
		{
			printf("Error : No negative argument.\n");
			return (0);
		}
	}
	return (1);
}

void	start_simulation(t_data *data)
{
	int	i;

	data->start_time = current_time_ms();
	i = 0;
	while (i < data->philo_nb)
	{
		data->philos[i].last_meal_time = data->start_time;
		pthread_create(&data->philos[i].thread, NULL,
			philosopher, &data->philos[i]);
		i++;
	}
}

int	main(int argc, char **argv)
{
	t_data		*data;
	pthread_t	monitor_thread;
	int			i;

	if (!check_args(argc, argv))
		return (1);
	data = malloc(sizeof(t_data));
	init_var(argc, argv, data);
	start_simulation(data);
	pthread_create(&monitor_thread, NULL, monitor, data);
	i = 0;
	while (i < data->philo_nb)
		pthread_join(data->philos[i++].thread, NULL);
	pthread_join(monitor_thread, NULL);
	free_and_destroy(data);
	return (0);
}
