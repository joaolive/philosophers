/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setup.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaolive <joaolive@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 11:28:07 by joaolive          #+#    #+#             */
/*   Updated: 2025/10/11 14:11:10 by joaolive         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @brief Initializes the array of fork mutexes.
 *
 * @details Allocates memory for the specified number of forks and
 * initializes each mutex. If a mutex initialization fails, cleans
 * up already initialized mutexes and returns NULL.
 *
 * @param total_forks Number of forks to initialize.
 * @param i Starting index for initialization (usually -1 to start from 0).
 * @return Pointer to the array of fork mutexes, or NULL on failure.
 */
static t_mutex	*init_forks(int total_forks, int i)
{
	t_mutex	*forks;

	forks = ft_calloc(total_forks, sizeof(t_mutex));
	if (!forks)
		return (NULL);
	while (++i < total_forks)
	{
		if (pthread_mutex_init(&forks[i], NULL) != 0)
		{
			clean_forks(forks, i);
			return (NULL);
		}
	}
	return (forks);
}

/**
 * @brief Initializes the array of philosophers.
 *
 * @details Allocates memory for the philosophers and sets their
 * IDs, fork pointers, table reference, and initializes their
 * eating mutex. If mutex initialization fails, cleans up and returns NULL.
 *
 * @param table Pointer to the simulation table.
 * @param i Starting index for initialization (usually -1 to start from 0).
 * @return Pointer to the array of philosophers, or NULL on failure.
 */
static t_philo	*init_philos(t_table *table, int i)
{
	t_philo	*philos;

	philos = ft_calloc(table->total_philo, sizeof(t_philo));
	if (!philos)
		return (NULL);
	while (++i < table->total_philo)
	{
		philos[i].id = i + 1;
		philos[i].eat_count = 0;
		philos[i].table = table;
		philos[i].l_fork = &table->forks[i];
		philos[i].r_fork = &table->forks[(i + 1) % table->total_philo];
		if (pthread_mutex_init(&philos[i].eat_lock, NULL) != 0)
		{
			clean_philos(philos, i);
			return (NULL);
		}
	}
	return (philos);
}

/**
 * @brief Initializes the simulation table.
 *
 * @details Allocates and sets up the main simulation table with the
 * number of philosophers, time-to-die, time-to-eat, time-to-sleep,
 * and optionally the total number of meals. Initializes global mutexes
 * for writing and simulation control. Returns NULL if allocation or
 * mutex initialization fails.
 *
 * @param ac Argument count from main.
 * @param av Argument vector from main.
 * @return Pointer to the initialized table, or NULL on failure.
 */
static t_table	*init_table(int ac, char **av)
{
	t_table	*table;

	table = ft_calloc(1, sizeof(t_table));
	if (!table)
		return (NULL);
	table->total_philo = (int) ft_atol(av[1]);
	table->time_die = ft_atol(av[2]);
	table->time_eat = ft_atol(av[3]);
	table->time_sleep = ft_atol(av[4]);
	table->total_eat = 0;
	if (ac == 6)
		table->total_eat = (int) ft_atol(av[5]);
	if (pthread_mutex_init(&table->write_lock, NULL) != 0
		|| pthread_mutex_init(&table->sim_lock, NULL) != 0)
	{
		free(table);
		return (NULL);
	}
	return (table);
}

/**
 * @brief Sets up the simulation.
 *
 * @details Validates input arguments, initializes the simulation table,
 * forks, and philosophers. If any step fails, cleans up and returns NULL.
 *
 * @param ac Argument count from main.
 * @param av Argument vector from main.
 * @return Pointer to the fully initialized simulation table, or NULL on failure.
 */
t_table	*setup(int ac, char **av)
{
	t_table	*table;

	if (!validate(ac, av, 0))
		return (NULL);
	table = init_table(ac, av);
	if (!table)
		return (NULL);
	table->forks = init_forks(table->total_philo, -1);
	table->philos = init_philos(table, -1);
	if (!table->philos || !table->forks)
	{
		cleanup(table);
		return (NULL);
	}
	return (table);
}
