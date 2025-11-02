#include "../includes/philo.h"

static int	validate_args(int ac, char **av)
{
	int	i;

	if (ac < 5 || ac > 6)
		return (0);
	i = 1;
	while (i < ac)
	{
		if (ft_atoi(av[i]) <= 0)
			return (0);
		i++;
	}
	return (1);
}

int	main(int ac, char **av)
{
	t_data	data;
	t_philo	*philos;

	if (!validate_args(ac, av))
	{
		printf("Error: Invalid arguments\n");
		return (1);
	}
	philos = NULL;
	if (init_all(&data, &philos, av) != 0)
		return (1);
	start_simulation(&data, philos);
	cleanup(&data, philos);
	return (0);
}