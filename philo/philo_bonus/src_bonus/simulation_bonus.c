#include "philo_bonus.h"

static void	create_processes(t_data *data)
{
	int		i;
	t_philo	philo;

	i = 0;
	while (i < data->philo_count)
	{
		data->pids[i] = fork();
		if (data->pids[i] == 0)
		{
			philo.id = i + 1;
			philo.meals_eaten = 0;
			philo.data = data;
			philo_routine(&philo);
		}
		i++;
	}
}

static void	kill_all(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->philo_count)
	{
		kill(data->pids[i], SIGKILL);
		i++;
	}
}

static void	wait_all(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->philo_count)
	{
		waitpid(-1, NULL, 0);
		i++;
	}
}

void	start_simulation(t_data *data)
{
	create_processes(data);
	sem_wait(data->death_sem);
	kill_all(data);
	wait_all(data);
}

void	cleanup(t_data *data)
{
	sem_close(data->forks);
	sem_close(data->write_sem);
	sem_close(data->death_sem);
	sem_unlink("/forks");
	sem_unlink("/write");
	sem_unlink("/death");
	free(data->pids);
}
