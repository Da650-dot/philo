#include "../includes/philo.h"

int	check_if_died(t_philo *philo)
{
	long	time;
	long	last_meal;

	pthread_mutex_lock(&philo->data->time_lock);
	last_meal = philo->last_meal_time;
	pthread_mutex_unlock(&philo->data->time_lock);
	
	time = get_time() - last_meal;
	
	if (time >= philo->data->time_to_die)
	{
		pthread_mutex_lock(&philo->data->death_lock);
		if (!philo->data->someone_died)
		{
			philo->data->someone_died = 1;
			pthread_mutex_unlock(&philo->data->death_lock);
			pthread_mutex_lock(&philo->data->write_lock);
			printf("%ld %d died\n", get_time() - philo->data->start_time, philo->id);
			pthread_mutex_unlock(&philo->data->write_lock);
		}
		else
			pthread_mutex_unlock(&philo->data->death_lock);
		return (1);
	}
	return (0);
}

static int	check_each_philo_meals(t_data *data, t_philo *philos)
{
	int	i;
	int	done;

	done = 1;
	i = 0;
	while (i < data->philo_count)
	{
		pthread_mutex_lock(&data->meal_lock);
		if (philos[i].meals_eaten < data->meals_required)
			done = 0;
		pthread_mutex_unlock(&data->meal_lock);
		if (!done)
			break;
		i++;
	}
	return (done);
}

int	check_all_ate(t_data *data, t_philo *philos)
{
	int	verification_count;
	int	done;

	if (data->meals_required == -1)
		return (0);
	verification_count = 0;
	while (verification_count < 3)
	{
		done = check_each_philo_meals(data, philos);
		if (!done)
			return (0);
		verification_count++;
		usleep(1000);
	}
	pthread_mutex_lock(&data->death_lock);
	data->someone_died = 1;
	pthread_mutex_unlock(&data->death_lock);
	return (1);
}

void	monitor(t_data *data, t_philo *philos)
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
		usleep(5000);
	}
}
