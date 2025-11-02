#include "philo_bonus.h"

static void	philo_eat(t_philo *philo)
{
	sem_wait(philo->data->forks);
	print_msg(philo, "has taken a fork");
	sem_wait(philo->data->forks);
	print_msg(philo, "has taken a fork");
	print_msg(philo, "is eating");
	philo->last_meal_time = get_time();
	philo->meals_eaten++;
	ft_sleep(philo->data->time_to_eat);
	sem_post(philo->data->forks);
	sem_post(philo->data->forks);
}

static void	*monitor_death(void *arg)
{
	t_philo	*philo;
	long	time;

	philo = (t_philo *)arg;
	while (1)
	{
		time = get_time() - philo->last_meal_time;
		if (time >= philo->data->time_to_die)
		{
			sem_wait(philo->data->write_sem);
			printf("%ld %d died\n", get_time() - philo->data->start_time,
				philo->id);
			sem_post(philo->data->death_sem);
			exit(1);
		}
		usleep(1000);
	}
	return (NULL);
}

static void	check_meals(t_philo *philo)
{
	if (philo->data->meals_required != -1
		&& philo->meals_eaten >= philo->data->meals_required)
		exit(0);
}

void	philo_routine(t_philo *philo)
{
	philo->last_meal_time = philo->data->start_time;
	pthread_create(&philo->monitor_thread, NULL, monitor_death, philo);
	pthread_detach(philo->monitor_thread);
	if (philo->id % 2 == 0)
		ft_sleep(philo->data->time_to_eat / 2);
	while (1)
	{
		philo_eat(philo);
		check_meals(philo);
		print_msg(philo, "is sleeping");
		ft_sleep(philo->data->time_to_sleep);
		print_msg(philo, "is thinking");
	}
}