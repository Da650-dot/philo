#include "../includes/philo.h"

static void	single_philo_eat(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	print_msg(philo, "has taken a fork");
	ft_sleep(philo->data->time_to_die, philo->data);
	pthread_mutex_unlock(philo->left_fork);
}

static void	update_meal_data(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->death_lock);
	philo->last_meal_time = get_time();
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->data->death_lock);
}

static void	philo_eat(t_philo *philo)
{
	if (philo->data->philo_count == 1)
		return (single_philo_eat(philo));
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->right_fork);
		print_msg(philo, "has taken a fork");
		pthread_mutex_lock(philo->left_fork);
		print_msg(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(philo->left_fork);
		print_msg(philo, "has taken a fork");
		pthread_mutex_lock(philo->right_fork);
		print_msg(philo, "has taken a fork");
	}
	print_msg(philo, "is eating");
	update_meal_data(philo);
	ft_sleep(philo->data->time_to_eat, philo->data);
	pthread_mutex_unlock(philo->right_fork);
	pthread_mutex_unlock(philo->left_fork);
}

static int	check_death(t_philo *philo)
{
	int	dead;

	pthread_mutex_lock(&philo->data->death_lock);
	dead = philo->data->someone_died;
	pthread_mutex_unlock(&philo->data->death_lock);
	return (dead);
}

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->id % 2 == 0)
		ft_sleep(philo->data->time_to_eat / 2, philo->data);
	while (!check_death(philo))
	{
		philo_eat(philo);
		if (check_death(philo))
			break ;
		print_msg(philo, "is sleeping");
		ft_sleep(philo->data->time_to_sleep, philo->data);
		if (check_death(philo))
			break ;
		print_msg(philo, "is thinking");
	}
	return (NULL);
}