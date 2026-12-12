/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youdih <youdih@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 10:39:39 by youdih            #+#    #+#             */
/*   Updated: 2026/10/25 10:39:40 by youdih           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	count_items(char const *s, char c)
{
	size_t	i;
	size_t	count;

	i = 0;
	count = 0;
	while (s[i])
	{
		if (s[i] != c)
		{
			while (s[i] && s[i] != c)
				i++;
			count++;
		}
		else
			i++;
	}
	return (count);
}

static void	clean(char **list, size_t i)
{
	size_t	j;

	j = 0;
	while (j < i)
	{
		free(list[j]);
		j++;
	}
	free(list);
}

static int	put_item(char const *s, size_t len, char **list, size_t *i)
{
	char	*item;

	item = malloc(sizeof(char) * (len + 1));
	if (!item)
	{
		clean(list, *i);
		return (0);
	}
	ft_strlcpy(item, s, len + 1);
	list[*i] = item;
	(*i)++;
	return (1);
}

static int	split_items(char const *s, char c, char **result)
{
	size_t	i;
	size_t	j;
	size_t	index;

	i = 0;
	index = 0;
	while (s[i])
	{
		j = i;
		if (s[i] != c)
		{
			while (s[i] && s[i] != c)
				i++;
			if (!put_item(s + j, i - j, result, &index))
			{
				return (0);
			}
		}
		else
			i++;
	}
	result[index] = NULL;
	return (1);
}

char	**ft_split(char const *s, char c)
{
	char	**result;

	if (!s)
		return (NULL);
	result = malloc(sizeof(char *) * (1 + count_items(s, c)));
	if (!result)
		return (result);
	if (!split_items(s, c, result))
		return (NULL);
	return (result);
}
