/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youdih <youdih@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 10:37:32 by youdih            #+#    #+#             */
/*   Updated: 2026/10/25 10:37:32 by youdih           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	count_length(long n)
{
	long	i;
	size_t	str_len;

	i = 1;
	str_len = 0;
	if (n == 0)
		str_len++;
	if (n < 0)
	{
		n = -n;
		str_len++;
	}
	while (n / i > 0)
	{
		str_len++;
		i *= 10;
	}
	return (str_len);
}

static void	make_str(long n, char *result, int len)
{
	int	min;

	min = 0;
	result[len--] = '\0';
	if (n < 0)
	{
		result[0] = '-';
		min = 1;
		n *= -1;
	}
	while (len >= min)
	{
		result[len] = (n % 10 + '0');
		n /= 10;
		len--;
	}
}

char	*ft_itoa(int n)
{
	size_t	len;
	char	*result;

	len = count_length(n);
	result = malloc(sizeof(char) * (len + 1));
	if (result != NULL)
	{
		make_str(n, result, len);
	}
	return (result);
}
