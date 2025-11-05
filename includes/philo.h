# ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>

typedef struct s_data
{
	int				philo_count;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				meals_required;
	int				someone_died;
	long			start_time;
	pthread_mutex_t	write_lock;
	pthread_mutex_t	death_lock;
	pthread_mutex_t meal_lock;
	pthread_mutex_t time_lock; 
	pthread_mutex_t	*forks;
}	t_data;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long			last_meal_time;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_data			*data;
}	t_philo;

int		ft_atoi(const char *str);
long	get_time(void);
void	ft_sleep(long ms, t_data *data);
void	print_msg(t_philo *philo, char *msg);
void	*routine(void *arg);
int		take_forks(t_philo *philo);
void	release_forks(t_philo *philo);
void	update_meal_info(t_philo *philo);
void	single_philo_case(t_philo *philo);
int		check_death(t_philo *philo);
int		init_all(t_data *data, t_philo **philos, char **av);
int		check_if_died(t_philo *philo);
int		check_all_ate(t_data *data, t_philo *philos);
void	monitor(t_data *data, t_philo *philos);
void	start_simulation(t_data *data, t_philo *philos);
void	cleanup(t_data *data, t_philo *philos);

#endif