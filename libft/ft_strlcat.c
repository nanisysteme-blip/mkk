/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youdih <youdih@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 10:40:12 by youdih            #+#    #+#             */
/*   Updated: 2026/10/25 10:40:16 by youdih           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dest, const char *src, size_t n)
{
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	while (i < n && dest[i])
		i++;
	if (n > 0 && n > i + 1)
	{
		while (src[j] && i + j + 1 < n)
		{
			dest[i + j] = src[j];
			j++;
		}
		dest[i + j] = 0;
		while (src[j])
			j++;
	}
	else
		while (src[j])
			j++;
	return (i + j);
}
