/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dde-sou2 <danilo.bleach12@gmail.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/18 00:00:00 by dde-sou2          #+#    #+#             */
/*   Updated: 2025/11/05 12:06:02 by dde-sou2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"


static void	philo_eat(t_philo *philo)
{
	if (philo->data->philo_count == 1)
		return (single_philo_case(philo));
	if (!take_forks(philo))
		return ;
	update_meal_info(philo);
	print_msg(philo, "is eating");
	ft_sleep(philo->data->time_to_eat, philo->data);
	release_forks(philo);
}

static void	philo_sleep_think(t_philo *philo)
{
	print_msg(philo, "is sleeping");
	ft_sleep(philo->data->time_to_sleep, philo->data);
	if (check_death(philo))
		return ;
	print_msg(philo, "is thinking");
	usleep(100);
}

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->id % 2 == 0)
		usleep(3000);
	else
		usleep(1000);
	while (!check_death(philo))
	{
		philo_eat(philo);
		if (check_death(philo))
			break ;
		philo_sleep_think(philo);
	}
	return (NULL);
}