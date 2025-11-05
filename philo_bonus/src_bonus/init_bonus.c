#include "../includes_bonus/philo_bonus.h"

static int	init_semaphores(t_data *data)
{
	sem_unlink("/forks");
	sem_unlink("/write");
	sem_unlink("/death");
	sem_unlink("/meal_check");
	sem_unlink("/stop");
	
	data->forks = sem_open("/forks", O_CREAT, 0644, data->philo_count);
	data->write_sem = sem_open("/write", O_CREAT, 0644, 1);
	data->death_sem = sem_open("/death", O_CREAT, 0644, 0);
	data->meal_check_sem = sem_open("/meal_check", O_CREAT, 0644, 1);
	data->stop_sem = sem_open("/stop", O_CREAT, 0644, 0);
	
	if (data->forks == SEM_FAILED || data->write_sem == SEM_FAILED ||
		data->death_sem == SEM_FAILED || data->meal_check_sem == SEM_FAILED ||
		data->stop_sem == SEM_FAILED)
		return (1);
	return (0);
}

int	init_all(t_data *data, char **av)
{
	data->philo_count = ft_atoi(av[1]);
	data->time_to_die = ft_atoi(av[2]);
	data->time_to_eat = ft_atoi(av[3]);
	data->time_to_sleep = ft_atoi(av[4]);
	if (av[5])
		data->meals_required = ft_atoi(av[5]);
	else
		data->meals_required = -1;
	
	data->start_time = get_time();
	data->pids = malloc(sizeof(pid_t) * data->philo_count);
	if (!data->pids)
		return (1);
	
printf("🎯 Inicializando semáforos...\n");
	if (init_semaphores(data))
	{
		printf("❌ ERRO: Falha ao criar semáforos\n");
		free(data->pids);
		return (1);
	}
	printf("✅ Semáforos criados com sucesso\n");
	return (0);

}