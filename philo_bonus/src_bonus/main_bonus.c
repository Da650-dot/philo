#include "../includes_bonus/philo_bonus.h"

static int	validate_args(int ac, char **av)
{
	int	i;

	if (ac < 5 || ac > 6)
		return (0);
	i = 1;
	while (i < ac)
	{
		if (!is_valid_number(av[i]) || ft_atoi(av[i]) <= 0)
			return (0);
		i++;
	}
	return (1);
}

int	main(int ac, char **av)
{
	t_data	data;

	printf("🎯 MAIN INICIADO - PID: %d\n", getpid());
	
	if (!validate_args(ac, av)) {
		printf("❌ Argumentos inválidos\n");
		return (1);
	}
		
	if (init_all(&data, av) != 0) {
		printf("❌ Falha na inicialização\n");
		return (1);
	}
		
	printf("🎯 CHAMANDO start_simulation\n");
	start_simulation(&data);
	printf("🎯 VOLTOU DO start_simulation\n");  // ⚠️ SE NÃO APARECER, CRASHOU!
	
	printf("🎯 FAZENDO CLEANUP\n");
	cleanup(&data);
	printf("🎯 CLEANUP COMPLETO\n");
	
	printf("✅ PROGRAMA TERMINOU CORRETAMENTE\n");
	return (0);
}