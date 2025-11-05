#include "../includes/philo.h"

int	check_death(t_philo *philo)
{
	int	dead;

	pthread_mutex_lock(&philo->data->death_lock);
	dead = philo->data->someone_died;
	pthread_mutex_unlock(&philo->data->death_lock);
	return (dead);
}

void	update_meal_info(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->time_lock);
	philo->last_meal_time = get_time();
	pthread_mutex_unlock(&philo->data->time_lock);
	pthread_mutex_lock(&philo->data->meal_lock);
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->data->meal_lock);
}

int	take_forks(t_philo *philo)
{
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;

	if (philo->id % 2 == 0)
	{
		first = philo->left_fork;
		second = philo->right_fork;
		usleep(1000);
	}
	else
	{
		first = philo->right_fork;
		second = philo->left_fork;
	}
	pthread_mutex_lock(first);
	print_msg(philo, "has taken a fork");
	if (check_death(philo))
	{
		pthread_mutex_unlock(first);
		return 0;
	}
	pthread_mutex_lock(second);
	print_msg(philo, "has taken a fork");
	return (1);
}

void	release_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_unlock(philo->right_fork);
		pthread_mutex_unlock(philo->left_fork);
	}
	else
	{
		pthread_mutex_unlock(philo->left_fork);
		pthread_mutex_unlock(philo->right_fork);
	}
}

void	single_philo_case(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	print_msg(philo, "has taken a fork");
	ft_sleep(philo->data->time_to_die, philo->data);
	pthread_mutex_unlock(philo->left_fork);
}