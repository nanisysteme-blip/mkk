/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youdih <youdih@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 10:40:02 by youdih            #+#    #+#             */
/*   Updated: 2026/10/25 10:40:02 by youdih           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	s1_len;
	size_t	s2_len;
	char	*result;

	if (!s1 && !s2)
		return (ft_strdup(""));
	if (s1 && !s2)
		return (ft_strdup(s1));
	if (s2 && !s1)
		return (ft_strdup(s2));
	s1_len = ft_strlen(s1);
	s2_len = ft_strlen(s2);
	if (s2_len == ((size_t)-1) || s1_len > ((size_t)-1) - s2_len - 1)
		return (NULL);
	result = malloc(sizeof(char) * (s1_len + s2_len + 1));
	if (result != NULL)
	{
		ft_strlcpy(result, s1, s1_len + 1);
		ft_strlcat(result, s2, s1_len + s2_len + 1);
	}
	return (result);
}
