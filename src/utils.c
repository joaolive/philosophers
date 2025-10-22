/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaolive <joaolive@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/10 10:54:56 by joaolive          #+#    #+#             */
/*   Updated: 2025/10/11 14:14:24 by joaolive         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * @brief Returns the current system time in milliseconds.
 *
 * @details Uses `gettimeofday()` to retrieve the current time with
 * microsecond precision and converts it to milliseconds.
 *
 * @return Current time in milliseconds.
 */
time_t	time_in_ms(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return (time.tv_sec * 1000 + time.tv_usec / 1000);
}

/**
 * @brief Synchronizes thread start with the simulation time.
 *
 * @details Busy-waits until the current time reaches the given
 * `start_time`, ensuring all threads begin execution simultaneously.
 *
 * @param start_time Target time (in milliseconds) for synchronized start.
 */
void	sync_start(time_t start_time)
{
	while (time_in_ms() < start_time)
		;
}

/**
 * @brief Allocates and zero-initializes memory.
 *
 * @details Similar to the standard `calloc`. Allocates memory for
 * `count` elements of `size` bytes each and sets all bytes to zero.
 * Returns NULL on overflow or allocation failure.
 *
 * @param count Number of elements to allocate.
 * @param size Size of each element in bytes.
 * @return Pointer to the allocated memory, or NULL on failure.
 */
void	*ft_calloc(size_t count, size_t size)
{
	void	*mem;
	size_t	len;

	if (size == 0 || count == 0)
		return (malloc(1));
	if (size && count > (size_t)-1 / size)
		return (NULL);
	len = count * size;
	mem = malloc(len);
	if (!mem)
		return (NULL);
	while (len--)
		((unsigned char *)mem)[len] = '\0';
	return (mem);
}

/**
 * @brief Converts a string to a long integer.
 *
 * @details Similar to the standard `atol`. Skips leading whitespace,
 * handles an optional '+' or '-' sign, and converts consecutive
 * numeric characters into a long integer.
 *
 * @param nptr Pointer to the null-terminated string to convert.
 * @return The converted long integer value.
 */
long	ft_atol(const char *nptr)
{
	size_t	i;
	long	sign;
	long	sum;

	i = 0;
	sign = 1;
	sum = 0;
	while (nptr[i] == 32 || (nptr[i] >= 9 && nptr[i] <= 13))
		i++;
	if (nptr[i] == '-' || nptr[i] == '+')
	{
		if (nptr[i] == '-')
			sign = -1;
		i++;
	}
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		sum = (sum * 10) + (nptr[i] - '0');
		i++;
	}
	return (sum * sign);
}

/**
 * @brief Checks if a string represents a valid integer number.
 *
 * @details Handles optional leading '+' or '-' signs and ensures
 * all remaining characters are digits. Returns 1 if the string is
 * a valid number, 0 otherwise.
 *
 * @param str Pointer to the null-terminated string to check.
 * @return 1 if the string is a valid number, 0 otherwise.
 */
int	ft_is_number(char *str)
{
	if (!str)
		return (0);
	if (*str == '+' || *str == '-')
		str++;
	if (!*str)
		return (0);
	while (*str)
	{
		if (!(*str >= '0' && *str <= '9'))
			return (0);
		str++;
	}
	return (1);
}
