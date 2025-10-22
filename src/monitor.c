/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaolive <joaolive@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 17:22:53 by joaolive          #+#    #+#             */
/*   Updated: 2025/10/11 14:01:59 by joaolive         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @brief Sets the simulation stop flag.
 *
 * @details Safely updates the `stop_sim` flag using a mutex to
 * prevent race conditions.
 *
 * @param table Pointer to the simulation table.
 * @param state Boolean value to set the stop flag.
 */
static void	stop_sim(t_table *table, bool state)
{
	pthread_mutex_lock(&table->sim_lock);
	table->stop_sim = state;
	pthread_mutex_unlock(&table->sim_lock);
}

/**
 * @brief Checks if a philosopher has died.
 *
 * @details Compares the time since the philosopher last ate with
 * `time_die`. If the philosopher has exceeded this time, the simulation
 * is stopped and a death message is printed.
 *
 * @param philo Pointer to the philosopher.
 * @return true if the philosopher has died, false otherwise.
 */
static bool	check_death(t_philo *philo)
{
	time_t	time;

	time = time_in_ms();
	if ((time - philo->last_eat) >= philo->table->time_die)
	{
		stop_sim(philo->table, true);
		print_msg(philo, true, MSG_DIED);
		return (true);
	}
	return (false);
}

/**
 * @brief Checks if the simulation stop conditions are met.
 *
 * @details Iterates through all philosophers to determine if any have died
 * or if all have reached the required number of meals. Stops the simulation
 * if any philosopher dies or if all have satisfied the eating condition.
 *
 * @param table Pointer to the simulation table.
 * @param i Starting index for iteration (usually -1 to start from 0).
 * @return true if the simulation should stop, false otherwise.
 */
static bool	check_stop_condition(t_table *table, int i)
{
	bool	all_satisfied;

	all_satisfied = true;
	while (++i < table->total_philo)
	{
		pthread_mutex_lock(&table->philos[i].eat_lock);
		if (check_death(&table->philos[i]))
		{
			pthread_mutex_unlock(&table->philos[i].eat_lock);
			return (true);
		}
		if (table->total_eat
			&& table->philos[i].eat_count < table->total_eat)
			all_satisfied = false;
		pthread_mutex_unlock(&table->philos[i].eat_lock);
	}
	if (table->total_eat && all_satisfied)
	{
		stop_sim(table, true);
		return (true);
	}
	return (false);
}

/**
 * @brief Monitors the simulation runtime.
 *
 * @details Runs in a separate thread to continuously check if any philosopher
 * has died or if all have completed the required number of meals. Stops
 * the simulation when a stop condition is met. Includes an initial sync
 * to align thread start times.
 *
 * @param data Pointer to the simulation table (cast to `t_table*`).
 * @return NULL when the simulation stops.
 */
void	*monitor_rountime(void *data)
{
	t_table	*table;

	table = (t_table *) data;
	stop_sim(table, false);
	sync_start(table->start_time);
	while (1)
	{
		if (check_stop_condition(table, -1))
			return (NULL);
		usleep(1000);
	}
	return (NULL);
}
