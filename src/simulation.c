#include "../includes/philo.h"


static void	start_threads(t_data *data, t_philo *philos)
{
	int	i;

	data->start_time = get_time();
	i = 0;
	while (i < data->philo_count)
	{
		philos[i].last_meal_time = data->start_time;
		pthread_create(&philos[i].thread, NULL, routine, &philos[i]);
		i++;
	}
}

static void	join_threads(t_data *data, t_philo *philos)
{
	int	i;

	i = 0;
	while (i < data->philo_count)
	{
		pthread_join(philos[i].thread, NULL);
		i++;
	}
}

// ⭐⭐ RENOMEIE para evitar conflito
static void	handle_single_philo(t_data *data)
{
	data->start_time = get_time();
	printf("0 1 has taken a fork\n");
	ft_sleep(data->time_to_die, data);
	printf("%d 1 died\n", data->time_to_die);
}

void	start_simulation(t_data *data, t_philo *philos)
{
	if (data->philo_count == 1)
		return (handle_single_philo(data));
	start_threads(data, philos);
	monitor(data, philos);
	join_threads(data, philos);
}

void	cleanup(t_data *data, t_philo *philos)
{
	int	i;

	if (!data)
		return;
	if (data->forks)
	{
		i = 0;
		while (i < data->philo_count)
		{
			pthread_mutex_destroy(&data->forks[i]);
			i++;
		}
		free(data->forks);
		data->forks = NULL;
	}
	pthread_mutex_destroy(&data->write_lock);
	pthread_mutex_destroy(&data->death_lock);
	pthread_mutex_destroy(&data->meal_lock);
	pthread_mutex_destroy(&data->time_lock);
	if (philos)
		free(philos);
}