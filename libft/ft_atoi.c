/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youdih <youdih@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 10:36:28 by youdih            #+#    #+#             */
/*   Updated: 2026/10/25 10:36:32 by youdih           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_atoi(const char *nptr)
{
	size_t	i;
	int		sign;
	long	result;

	i = 0;
	sign = 1;
	result = 0;
	while (nptr[i] && ft_strchr(" \n\t\v\f\r", nptr[i]) != NULL)
		i++;
	if (nptr[i] && (nptr[i] == '+' || nptr[i] == '-'))
		if (nptr[i++] == '-')
			sign = -1;
	while (nptr[i] && ft_isdigit(nptr[i]))
	{
		if (((result == LONG_MAX / 10 && nptr[i] > '7')
				|| (result > LONG_MAX / 10)) && sign < 0)
			return (0);
		else if (((result == LONG_MAX / 10 && nptr[i] > '6')
				|| (result > LONG_MAX / 10)) && sign > 0)
			return (-1);
		result = (result * 10) + nptr[i++] - '0';
	}
	return (result * sign);
}
