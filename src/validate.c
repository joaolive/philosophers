/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaolive <joaolive@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 10:55:20 by joaolive          #+#    #+#             */
/*   Updated: 2025/10/11 14:16:49 by joaolive         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @brief Checks if a string is a valid positive int
 *
 * @details Uses `ft_is_number` to verify numeric format and `ft_atol` to
 * convert the string. Returns false if the number is zero, negative, or
 * exceeds `INT_MAX`.
 *
 * @param arg Pointer to the null-terminated string to validate.
 * @return true if the string is a valid positive integer, false otherwise.
 */
static bool	is_valid(char *arg)
{
	long	num;

	if (!ft_is_number(arg))
		return (false);
	num = ft_atol(arg);
	if (num <= 0 || num > INT_MAX)
		return (false);
	return (true);
}

/**
 * @brief Validates program arguments.
 *
 * @details Ensures the argument count is correct (5 or 6) and that
 * each argument represents a valid positive integer.
 *
 * @param ac Argument count from main.
 * @param av Argument vector from main.
 * @param i Starting index for iteration (usually 0).
 * @return true if all arguments are valid, false otherwise.
 */
bool	validate(int ac, char **av, int i)
{
	if (ac < 5 || ac > 6)
		return (false);
	while (++i < ac)
	{
		if (!is_valid(av[i]))
			return (false);
	}
	return (true);
}
