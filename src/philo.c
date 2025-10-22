/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaolive <joaolive@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 17:06:32 by joaolive          #+#    #+#             */
/*   Updated: 2025/10/11 14:07:38 by joaolive         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @brief Sleeps for a given duration while monitoring simulation stop.
 *
 * @details Busy-waits until the specified time has elapsed, but
 * periodically checks if the simulation has been stopped to exit early.
 *
 * @param table Pointer to the simulation table.
 * @param time Duration to sleep in milliseconds.
 */
static void	sleep_rountime(t_table *table, time_t time)
{
	time_t	wake_up;

	wake_up = time_in_ms() + time;
	while (time_in_ms() < wake_up)
	{
		if (is_sim_stopped(table))
			break ;
		usleep(100);
	}
}

/**
 * @brief Executes the philosopher's eating phase.
 *
 * @details Locks the forks in a specific order to avoid deadlocks,
 * prints messages for taking forks and eating, updates the last meal
 * time and eat count, sleeps for the eating duration, and then
 * releases the forks.
 *
 * @param philo Pointer to the philosopher.
 */
static void	eat_rountime(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->l_fork);
		print_msg(philo, false, MSG_FORK);
		pthread_mutex_lock(philo->r_fork);
		print_msg(philo, false, MSG_FORK);
	}
	else
	{
		pthread_mutex_lock(philo->r_fork);
		print_msg(philo, false, MSG_FORK);
		pthread_mutex_lock(philo->l_fork);
		print_msg(philo, false, MSG_FORK);
	}
	print_msg(philo, false, MSG_EAT);
	pthread_mutex_lock(&philo->eat_lock);
	philo->last_eat = time_in_ms();
	philo->eat_count++;
	pthread_mutex_unlock(&philo->eat_lock);
	sleep_rountime(philo->table, philo->table->time_eat);
	pthread_mutex_unlock(philo->l_fork);
	pthread_mutex_unlock(philo->r_fork);
}

/**
 * @brief Executes the philosopher's thinking phase with dynamic timing.
 *
 * @details Calculates a safe thinking duration based on time since the last
 * meal and the philosopher's time-to-die. The duration is clamped to avoid
 * simultaneous fork grabs or excessive inactivity. Optionally suppresses
 * the "thinking" message during initial synchronization.
 *
 * @param philo Pointer to the philosopher.
 * @param silence If true, suppresses the "is thinking" message.
 */
static void	think_rountime(t_philo *philo, bool silence)
{
	time_t	time_since_last_eat;
	time_t	time_to_die;
	time_t	think_time;

	pthread_mutex_lock(&philo->eat_lock);
	time_since_last_eat = time_in_ms() - philo->last_eat;
	pthread_mutex_unlock(&philo->eat_lock);
	time_to_die = philo->table->time_die - time_since_last_eat;
	think_time = (time_to_die - philo->table->time_eat) / 2;
	if (think_time < 0)
		think_time = 0;
	if (silence && think_time == 0)
		think_time = MIN_SILENT_THINK_TIME;
	if (think_time > MAX_THINK_TIME)
		think_time = CLAMPED_THINK_TIME;
	if (!silence)
		print_msg(philo, false, MSG_THINK);
	sleep_rountime(philo->table, think_time);
}

/**
 * @brief Main routine for a philosopher thread.
 *
 * @details Initializes the last meal time, synchronizes start, and handles
 * the philosopher's lifecycle: eating, sleeping, and thinking. Special
 * handling is included for a single philosopher. Continues until the
 * simulation is stopped.
 *
 * @param data Pointer to the philosopher structure (cast to `t_philo*`).
 * @return NULL when the thread finishes.
 */
void	*philo_rountime(void *data)
{
	t_philo	*philo;

	philo = (t_philo *) data;
	pthread_mutex_lock(&philo->eat_lock);
	philo->last_eat = philo->table->start_time;
	pthread_mutex_unlock(&philo->eat_lock);
	sync_start(philo->table->start_time);
	if (philo->table->total_philo == 1)
	{
		sleep_rountime(philo->table, philo->table->time_die);
		print_msg(philo, false, MSG_DIED);
		return (NULL);
	}
	if (philo->id % 2 == 0)
		think_rountime(philo, true);
	while (!is_sim_stopped(philo->table))
	{
		eat_rountime(philo);
		sleep_rountime(philo->table, philo->table->time_sleep);
		think_rountime(philo, false);
	}
	return (NULL);
}
