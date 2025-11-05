#include "../includes_bonus/philo_bonus.h"

void	check_meals(t_philo *philo)
{
	if (philo->data->meals_required != -1)
	{
		sem_wait(philo->data->meal_check_sem);
		if (philo->meals_eaten >= philo->data->meals_required)
		{
			sem_post(philo->data->meal_check_sem);
			exit(0);
		}
		sem_post(philo->data->meal_check_sem);
	}
}

void	philo_eat(t_philo *philo)
{
	sem_wait(philo->data->forks);
	print_msg(philo, "has taken a fork");
	
	if (philo->data->philo_count == 1)
	{
		ft_sleep(philo->data->time_to_die + 10);
		sem_post(philo->data->forks);
		return ;
	}
	
	sem_wait(philo->data->forks);
	print_msg(philo, "has taken a fork");
	
	sem_wait(philo->data->meal_check_sem);
	philo->last_meal_time = get_time();
	print_msg(philo, "is eating");
	sem_post(philo->data->meal_check_sem);
	
	ft_sleep(philo->data->time_to_eat);
	
	sem_wait(philo->data->meal_check_sem);
	philo->meals_eaten++;
	sem_post(philo->data->meal_check_sem);
	
	sem_post(philo->data->forks);
	sem_post(philo->data->forks);
}

void	*monitor_death(void *arg)
{
	t_philo	*philo = (t_philo *)arg;
	
	while (1) {
		usleep(1000);
		
		sem_wait(philo->data->meal_check_sem);
		long time_since_last_meal = get_time() - philo->last_meal_time;
		sem_post(philo->data->meal_check_sem);
		
		// ⚠️ CORREÇÃO: Use >= em vez de >
		if (time_since_last_meal >= philo->data->time_to_die) {
			printf("🚨 FILÓSOFO %d MORREU! Tempo: %ldms (limite: %dms)\n", 
				   philo->id, time_since_last_meal, philo->data->time_to_die);
			
			sem_wait(philo->data->write_sem);
			printf("%ld %d died\n", get_time() - philo->data->start_time, philo->id);
			sem_post(philo->data->write_sem);
			
			printf("📤 Postando no death_sem...\n");
			sem_post(philo->data->death_sem);
			exit(1);
		}
	}
	return (NULL);
}

void	philo_routine(t_philo *philo)
{
	pthread_t	death_thread;

	philo->last_meal_time = philo->data->start_time;
	philo->meals_eaten = 0;
	
	if (pthread_create(&death_thread, NULL, monitor_death, philo) != 0)
		exit(1);
	pthread_detach(death_thread);
	
	if (philo->id % 2 == 0)
		usleep(philo->data->time_to_eat * 1000 / 2);
	
	while (1)
	{
		philo_eat(philo);
		check_meals(philo);
		
		print_msg(philo, "is sleeping");
		ft_sleep(philo->data->time_to_sleep);
		
		print_msg(philo, "is thinking");
		usleep(1000);
	}
}