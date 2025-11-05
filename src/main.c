#include "../includes/philo.h"

static int	is_valid_number(char *str)
{
	int	i;

	i = 0;

	if (str[i] == '+')
		i++;

	if (str[i] == '\0')
		return (0);

	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

static int	validate_args(int ac, char **av)
{
	int	i;

	if (ac < 5 || ac > 6)
		return (0);
	i = 1;
	while (i < ac)
	{
		// ⭐⭐ ADICIONE esta linha para usar a função!
		if (!is_valid_number(av[i]))
			return (0);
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

	philos = NULL;
	
	if (!validate_args(ac, av))
		return (1);
		
	if (init_all(&data, &philos, av) != 0)
		return (1);
		
	start_simulation(&data, philos);
	cleanup(&data, philos);

	return (0);
}