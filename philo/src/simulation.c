#include "../includes/philo.h"

static int	check_if_died(t_philo *philo)
{
	long	time;

	pthread_mutex_lock(&philo->data->death_lock);
	time = get_time() - philo->last_meal_time;
	if (time >= philo->data->time_to_die)
	{
		philo->data->someone_died = 1;
		pthread_mutex_unlock(&philo->data->death_lock);
		pthread_mutex_lock(&philo->data->write_lock);
		printf("%ld %d died\n", get_time() - philo->data->start_time,
			philo->id);
		pthread_mutex_unlock(&philo->data->write_lock);
		return (1);
	}
	pthread_mutex_unlock(&philo->data->death_lock);
	return (0);
}

static int	check_all_ate(t_data *data, t_philo *philos)
{
	int	i;
	int	done;

	if (data->meals_required == -1)
		return (0);
	i = 0;
	done = 1;
	while (i < data->philo_count)
	{
		pthread_mutex_lock(&data->death_lock);
		if (philos[i].meals_eaten < data->meals_required)
			done = 0;
		pthread_mutex_unlock(&data->death_lock);
		i++;
	}
	if (done)
	{
		pthread_mutex_lock(&data->death_lock);
		data->someone_died = 1;
		pthread_mutex_unlock(&data->death_lock);
	}
	return (done);
}

static void	monitor(t_data *data, t_philo *philos)
{
	int	i;

	while (1)
	{
		i = 0;
		while (i < data->philo_count)
		{
			if (check_if_died(&philos[i]))
				return ;
			i++;
		}
		if (check_all_ate(data, philos))
			return ;
		usleep(1000);
	}
}

void	start_simulation(t_data *data, t_philo *philos)
{
	int	i;

	i = 0;
	while (i < data->philo_count)
	{
		pthread_create(&philos[i].thread, NULL, routine, &philos[i]);
		i++;
	}
	monitor(data, philos);
	i = 0;
	while (i < data->philo_count)
	{
		pthread_join(philos[i].thread, NULL);
		i++;
	}
}

void	cleanup(t_data *data, t_philo *philos)
{
	int	i;

	i = 0;
	while (i < data->philo_count)
	{
		pthread_mutex_destroy(&data->forks[i]);
		i++;
	}
	pthread_mutex_destroy(&data->write_lock);
	pthread_mutex_destroy(&data->death_lock);
	free(data->forks);
	free(philos);
}