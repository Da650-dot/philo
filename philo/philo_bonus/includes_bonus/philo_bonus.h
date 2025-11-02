#ifndef PHILO_BONUS_H
# define PHILO_BONUS_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>
# include <semaphore.h>
# include <signal.h>
# include <sys/wait.h>
# include <fcntl.h>

typedef struct s_data
{
	int				philo_count;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				meals_required;
	long			start_time;
	sem_t			*forks;
	sem_t			*write_sem;
	sem_t			*death_sem;
	pid_t			*pids;
}	t_data;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long			last_meal_time;
	t_data			*data;
	pthread_t		monitor_thread;
}	t_philo;

int		ft_atoi(const char *str);
long	get_time(void);
void	ft_sleep(long ms);
void	print_msg(t_philo *philo, char *msg);
void	philo_routine(t_philo *philo);
int		init_all(t_data *data, char **av);
void	start_simulation(t_data *data);
void	cleanup(t_data *data);

#endif