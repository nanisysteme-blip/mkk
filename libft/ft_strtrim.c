/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youdih <youdih@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 10:41:03 by youdih            #+#    #+#             */
/*   Updated: 2026/10/25 10:41:03 by youdih           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	get_starting_index(char const *s1, char const *set)
{
	size_t	i;

	i = 0;
	while (s1[i])
	{
		if (!ft_strchr(set, s1[i]))
			return (i);
		i++;
	}
	return (i);
}

static size_t	get_ending_index(char const *s1, char const *set, size_t length)
{
	size_t	i;

	i = length;
	while (i > 0)
	{
		i--;
		if (!ft_strchr(set, s1[i]))
			return (i);
	}
	return (i);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	char		*result;
	size_t		length;
	size_t		start_index;
	size_t		end_index;
	size_t		result_size;

	if (!s1 || !set)
		return (NULL);
	length = ft_strlen(s1);
	start_index = get_starting_index(s1, set);
	end_index = get_ending_index(s1, set, length);
	if (start_index == length)
		result_size = 1;
	else if (end_index <= ((size_t)-1) - 2)
		result_size = end_index - start_index + 2;
	else
		return (NULL);
	result = malloc(sizeof(char) * result_size);
	if (!result)
		return (NULL);
	ft_strlcpy(result, s1 + start_index, result_size);
	return (result);
}
