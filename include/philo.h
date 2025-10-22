/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaolive <joaolive@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 19:46:07 by joaolive          #+#    #+#             */
/*   Updated: 2025/10/11 14:13:58 by joaolive         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# define _DEFAULT_SOURCE

# include <stdlib.h>
# include <stdio.h>
# include <limits.h>
# include <unistd.h>
# include <pthread.h>
# include <stdbool.h>
# include <sys/time.h>

# define MSG_EAT   "\033[0;32m🍝 is eating\033[0m"
# define MSG_SLEEP "\033[0;34m😴 is sleeping\033[0m"
# define MSG_THINK "\033[0;33m💭 is thinking\033[0m"
# define MSG_FORK  "\033[0;37m🍴 has taken a fork\033[0m"
# define MSG_DIED  "\033[0;31m💀 died\033[0m"

# define MAX_THINK_TIME 600
# define CLAMPED_THINK_TIME 200
# define MIN_SILENT_THINK_TIME 1

typedef pthread_mutex_t	t_mutex;
typedef struct s_philo	t_philo;

typedef struct s_table
{
	pthread_t	monitor;
	int			total_philo;
	time_t		start_time;
	time_t		time_die;
	time_t		time_eat;
	time_t		time_sleep;
	int			total_eat;
	bool		stop_sim;
	t_philo		*philos;
	t_mutex		*forks;
	t_mutex		write_lock;
	t_mutex		sim_lock;
}	t_table;

typedef struct s_philo
{
	int			id;
	pthread_t	thread_id;
	t_mutex		*l_fork;
	t_mutex		*r_fork;
	t_mutex		eat_lock;
	int			eat_count;
	time_t		last_eat;
	t_table		*table;
}	t_philo;

t_table	*setup(int ac, char **av);
void	*monitor_rountime(void *data);
void	*philo_rountime(void *data);
void	cleanup(t_table *table);
void	clean_forks(t_mutex *forks, int i);
void	clean_philos(t_philo *philos, int i);
bool	is_sim_stopped(t_table *table);
void	print_msg(t_philo *philo, bool monitor_report, const char *msg);
time_t	time_in_ms(void);
void	sync_start(time_t start_time);
void	*ft_calloc(size_t count, size_t size);
long	ft_atol(const char *nptr);
int		ft_is_number(char *str);
bool	validate(int ac, char **av, int i);
#endif
