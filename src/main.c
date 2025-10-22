/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaolive <joaolive@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 16:25:37 by joaolive          #+#    #+#             */
/*   Updated: 2025/10/11 14:19:25 by joaolive         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @brief Starts the simulation by creating philosopher and monitor threads.
 *
 * @details Sets the simulation start time with a small offset to stagger
 * thread execution. Creates a thread for each philosopher and, if there
 * are multiple philosophers, creates a monitor thread to observe the simulation.
 *
 * @param table Pointer to the simulation table.
 * @param i Starting index for thread creation (usually -1 to start from 0).
 * @return true if all threads were successfully created, false otherwise.
 */
static bool	start_sim(t_table *table, int i)
{
	table->start_time = time_in_ms() + (table->total_philo * 2 * 10);
	while (++i < table->total_philo)
	{
		if (pthread_create(&table->philos[i].thread_id, NULL,
				&philo_rountime, &table->philos[i]) != 0)
			return (false);
	}
	if (table->total_philo > 1)
	{
		if (pthread_create(&table->monitor, NULL,
				&monitor_rountime, table) != 0)
			return (false);
	}
	return (true);
}

/**
 * @brief Stops the simulation and cleans up resources.
 *
 * @details Joins all philosopher threads and the monitor thread (if present),
 * then calls `cleanup` to free all allocated resources.
 *
 * @param table Pointer to the simulation table.
 * @param i Starting index for joining philosopher threads
 */
static void	stop_sim(t_table *table, int i)
{
	while (++i < table->total_philo)
		pthread_join(table->philos[i].thread_id, NULL);
	if (table->total_philo > 1)
		pthread_join(table->monitor, NULL);
	cleanup(table);
}

/**
 * @brief Entry point of the philosophers simulation program.
 *
 * @details Sets up the simulation, starts philosopher and monitor threads,
 * and stops the simulation once finished. Cleans up resources on failure
 * or at the end.
 *
 * @param ac Argument count.
 * @param av Argument vector.
 * @return 0 on successful execution, 1 on failure.
 */
int	main(int ac, char **av)
{
	t_table	*table;

	table = setup(ac, av);
	if (!table)
		return (1);
	if (!start_sim(table, -1))
	{
		cleanup(table);
		return (1);
	}
	stop_sim(table, -1);
	return (0);
}
