/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaolive <joaolive@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 16:57:42 by joaolive          #+#    #+#             */
/*   Updated: 2025/10/11 14:03:36 by joaolive         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @brief Cleans up philosopher resources.
 *
 * @details Destroys all `eat_lock` mutexes from the philosopher array
 * and frees the allocated memory.
 *
 * @param philos Pointer to the philosopher array.
 * @param i Number of philosophers to clean up.
 */
void	clean_philos(t_philo *philos, int i)
{
	while (i--)
		pthread_mutex_destroy(&philos[i].eat_lock);
	free(philos);
}

/**
 * @brief Cleans up fork resources.
 *
 * @details Destroys all fork mutexes and frees the allocated memory.
 *
 * @param forks Pointer to the array of fork mutexes.
 * @param i Number of forks to clean up.
 */
void	clean_forks(t_mutex *forks, int i)
{
	while (i--)
		pthread_mutex_destroy(&forks[i]);
	free(forks);
}

/**
 * @brief Cleans up all simulation resources.
 *
 * @details Frees philosophers and forks, destroys global mutexes,
 * and releases the memory allocated for the simulation table.
 * Safely handles null pointers.
 *
 * @param table Pointer to the main simulation table.
 */
void	cleanup(t_table *table)
{
	if (!table)
		return ;
	if (table->philos)
		clean_philos(table->philos, table->total_philo);
	if (table->forks)
		clean_forks(table->forks, table->total_philo);
	pthread_mutex_destroy(&table->write_lock);
	pthread_mutex_destroy(&table->sim_lock);
	free(table);
}

/**
 * @brief Checks if the simulation has been stopped.
 *
 * @details Safely reads the `stop_sim` flag using a mutex to
 * prevent race conditions.
 *
 * @param table Pointer to the simulation table.
 * @return true if the simulation is stopped, false otherwise.
 */
bool	is_sim_stopped(t_table *table)
{
	bool	value;

	pthread_mutex_lock(&table->sim_lock);
	value = table->stop_sim;
	pthread_mutex_unlock(&table->sim_lock);
	return (value);
}

/**
 * @brief Prints a message for a philosopher.
 *
 * @details Safely prints a timestamped message for the given philosopher.
 * Locks the write mutex to avoid concurrent printing. If the simulation
 * has stopped, only prints messages marked as monitor reports.
 *
 * @param philo Pointer to the philosopher.
 * @param monitor_report If true, prints messages after simulation stops
 * @param msg Message string to print.
 */
void	print_msg(t_philo *philo, bool monitor_report, const char *msg)
{
	time_t	time;

	pthread_mutex_lock(&philo->table->write_lock);
	time = time_in_ms() - philo->table->start_time;
	if (is_sim_stopped(philo->table))
	{
		if (monitor_report)
			printf("%ld %d %s\n", (long) time, philo->id, msg);
		pthread_mutex_unlock(&philo->table->write_lock);
		return ;
	}
	printf("%ld %d %s\n", (long) time, philo->id, msg);
	pthread_mutex_unlock(&philo->table->write_lock);
}
