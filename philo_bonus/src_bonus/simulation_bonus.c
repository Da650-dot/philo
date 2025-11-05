#include "../includes_bonus/philo_bonus.h"
#include <time.h> 

static void	create_processes(t_data *data)
{
	int		i;
	t_philo	philo;

	printf("🎯 Criando %d processos filhos...\n", data->philo_count);
	i = 0;
	while (i < data->philo_count)
	{
		data->pids[i] = fork();
		if (data->pids[i] == 0)
		{
			printf("👶 Processo filho %d criado (PID: %d)\n", i, getpid());
			philo.id = i + 1;
			philo.data = data;
			philo_routine(&philo);
		}
		else if (data->pids[i] < 0)
		{
			printf("❌ ERRO ao criar processo %d\n", i);
			exit(1);
		}
		else
		{
			printf("✅ Processo %d criado com PID: %d\n", i, data->pids[i]);
		}
		i++;
	}
	printf("🎯 Total de processos criados: %d\n", data->philo_count);
}
void	start_simulation(t_data *data)
{
	printf("🚀 INICIANDO SIMULAÇÃO - PID: %d (vou ficar vivo!)\n", getpid());
	
	create_processes(data);
	
	// ⚠️ GARANTIR que processo principal NÃO morra
	printf("🛡️  Processo principal BLOQUEADO no sem_wait()...\n");
	
	// BLOQUEIA aqui e SÓ SAI quando receber death_sem
	sem_wait(data->death_sem);
	
	printf("💀 Sinal de morte recebido - ainda estou vivo!\n");
	
	// AGORA pode matar e esperar os filhos
	kill_all_processes(data);
	
	printf("⏳ Aguardando filhos...\n");
	int i = 0;
	while (i < data->philo_count) {
		if (data->pids[i] > 0) {
			printf("Esperando filho %d (PID: %d)...\n", i, data->pids[i]);
			waitpid(data->pids[i], NULL, 0);
			printf("✅ Filho %d terminou\n", i);
		}
		i++;
	}
	
	printf("🎉 SIMULAÇÃO COMPLETA - Processo principal saindo\n");
}

void	kill_all_processes(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->philo_count)
	{
		if (data->pids[i] > 0)
			kill(data->pids[i], SIGKILL);
		i++;
	}
}

void	cleanup(t_data *data)
{
	if (!data)
		return ;
	
	kill_all_processes(data);
	
	if (data->pids)
	{
		free(data->pids);
		data->pids = NULL;
	}
	
	if (data->forks != SEM_FAILED)
	{
		sem_close(data->forks);
		sem_unlink("/forks");
	}
	if (data->write_sem != SEM_FAILED)
	{
		sem_close(data->write_sem);
		sem_unlink("/write");
	}
	if (data->death_sem != SEM_FAILED)
	{
		sem_close(data->death_sem);
		sem_unlink("/death");
	}
	if (data->meal_check_sem != SEM_FAILED)
	{
		sem_close(data->meal_check_sem);
		sem_unlink("/meal_check");
	}
	if (data->stop_sem != SEM_FAILED)
	{
		sem_close(data->stop_sem);
		sem_unlink("/stop");
	}
}