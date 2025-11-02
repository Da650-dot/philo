#include "../includes/philo.h"

int	ft_atoi(const char *str)
{
	long	result;
	int		i;

	result = 0;
	i = 0;
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '+')
		i++;
	while (str[i] >= '0' && str[i] <= '9')
	{
		result = result * 10 + (str[i] - '0');
		if (result > 2147483647)
			return (-1);
		i++;
	}
	return ((int)result);
}

long	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

void	ft_sleep(long ms, t_data *data)
{
	long	start;
	long	current;

	start = get_time();
	while ((current = get_time()) - start < ms)
	{
		usleep(300);  // Reduzi para 300us - mais preciso
		pthread_mutex_lock(&data->death_lock);
		if (data->someone_died)
		{
			pthread_mutex_unlock(&data->death_lock);
			break ;
		}
		pthread_mutex_unlock(&data->death_lock);
	}
}
void	print_msg(t_philo *philo, char *msg)
{
	long	time;
	int		died;

	pthread_mutex_lock(&philo->data->write_lock);
	pthread_mutex_lock(&philo->data->death_lock);
	died = philo->data->someone_died;
	pthread_mutex_unlock(&philo->data->death_lock);
	if (!died)
	{
		time = get_time() - philo->data->start_time;
		printf("%ld %d %s\n", time, philo->id, msg);
	}
	pthread_mutex_unlock(&philo->data->write_lock);
}