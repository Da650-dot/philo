#include "../includes/philo.h"

static int	init_data(t_data *data, char **av)
{
	data->philo_count = ft_atoi(av[1]);
	data->time_to_die = ft_atoi(av[2]);
	data->time_to_eat = ft_atoi(av[3]);
	data->time_to_sleep = ft_atoi(av[4]);
	if (av[5])
		data->meals_required = ft_atoi(av[5]);
	else
		data->meals_required = -1;
	data->someone_died = 0;
	data->start_time = get_time();
	data->write_lock = (pthread_mutex_t)PTHREAD_MUTEX_INITIALIZER;
	data->death_lock = (pthread_mutex_t)PTHREAD_MUTEX_INITIALIZER; 
	data->meal_lock = (pthread_mutex_t)PTHREAD_MUTEX_INITIALIZER;
	data->time_lock = (pthread_mutex_t)PTHREAD_MUTEX_INITIALIZER;
	
	if (pthread_mutex_init(&data->write_lock, NULL))
		return (1);
	if (pthread_mutex_init(&data->death_lock, NULL))
		return (1);
	if (pthread_mutex_init(&data->meal_lock, NULL))
		return (1);
	if (pthread_mutex_init(&data->time_lock, NULL))
		return (1);
	return (0);
}

static int	init_forks(t_data *data)
{
	int	i;

	data->forks = malloc(sizeof(pthread_mutex_t) * data->philo_count);
	if (!data->forks)
		return (1);
	i = 0;
	while (i < data->philo_count)
	{
		if (pthread_mutex_init(&data->forks[i], NULL))
			return (1);
		i++;
	}
	return (0);
}

static int	init_philos(t_data *data, t_philo **philos)
{
	int	i;

	*philos = malloc(sizeof(t_philo) * data->philo_count);
	if (!*philos)
		return (1);
	i = 0;
	while (i < data->philo_count)
	{
		(*philos)[i].id = i + 1;
		(*philos)[i].meals_eaten = 0;
		(*philos)[i].last_meal_time = data->start_time;
		(*philos)[i].data = data;
		(*philos)[i].left_fork = &data->forks[i];
		(*philos)[i].right_fork = &data->forks[(i + 1) % data->philo_count];
		i++;
	}
	return (0);
}

int	init_all(t_data *data, t_philo **philos, char **av)
{
	if (init_data(data, av))
		return (1);
	if (init_forks(data))
		return (1);
	if (init_philos(data, philos))
		return (1);
	return (0);
}