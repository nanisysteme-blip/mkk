/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youdih <youdih@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 10:40:58 by youdih            #+#    #+#             */
/*   Updated: 2026/10/25 10:40:59 by youdih           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	char	*l;

	l = NULL;
	while (*s)
	{
		if ((unsigned char)(*s) == (unsigned char)c)
			l = (char *)s;
		s++;
	}
	if ((unsigned char)(*s) == (unsigned char)c)
		l = (char *)s;
	return (l);
}
