/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtraore <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 21:00:04 by dtraore           #+#    #+#             */
/*   Updated: 2026/12/09 08:50:47 by dtraore          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

static size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	src_len;
	size_t	dst_len;
	size_t	i;

	dst_len = 0;
	while (dst_len < size && dst[dst_len])
		dst_len++;
	src_len = 0;
	while (src[src_len])
		src_len++;
	if (size <= dst_len)
		return (src_len + size);
	i = 0;
	while ((i + 1 + dst_len) < size && src[i])
	{
		dst[dst_len + i] = src[i];
		i++;
	}
	dst[dst_len + i] = '\0';
	return (dst_len + src_len);
}

static size_t	ft_strlcpy(char *dest, const char *src, size_t size)
{
	size_t	i;

	if (size == 0)
		return (ft_strlen(src));
	i = 0;
	while (i < size - 1 && src[i])
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (ft_strlen(src));
}

static char	*ft_strdup(const char *s)
{
	size_t	len;
	char	*copy;

	len = ft_strlen(s);
	copy = malloc(len + 1);
	if (!copy)
		return (NULL);
	ft_strlcpy(copy, s, len + 1);
	return (copy);
}

static char	*ft_strchr(const char *s, int c)
{
	size_t	i;

	i = 0;
	while (s[i])
	{
		if (s[i] == (char)c)
			return ((char *)(s + i));
		i++;
	}
	if (s[i] == (char)c)
		return ((char *)(s + i));
	return (NULL);
}

static char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	len_s1;
	size_t	len_s2;
	char	*str;

	if (!s1 || !s2)
		return (NULL);
	len_s1 = ft_strlen(s1);
	len_s2 = ft_strlen(s2);
	str = malloc(len_s1 + len_s2 + 1);
	if (!str)
		return (NULL);
	ft_strlcpy(str, s1, len_s1 + 1);
	ft_strlcat(str, s2, len_s2 + len_s1 + 1);
	return (str);
}

static char	*ft_check(char **strash)
{
	char	*new_line;
	int		count;
	char	*post;
	char	*tmp;

	count = 0;
	if (!*strash || !**strash)
		return (NULL);
	post = ft_strchr(*strash, '\n');
	if (post != NULL)
	{
		while ((*strash)[count] != '\n')
			count++;
		new_line = malloc(count + 2);
		if (!new_line)
			return (NULL);
		count = 0;
		while ((*strash)[count] != '\n')
		{
			new_line[count] = (*strash)[count];
			count++;
		}
		new_line[count] = '\n';
		new_line[count + 1] = '\0';
		tmp = *strash;
		*strash = ft_strdup(post + 1);
		free(tmp);
		return (new_line);
	}
	return (NULL);
}

static char	*ft_read(int fd, char **strash)
{
	ssize_t	n_read;
	char	*tmp;
	char	*buff;
	char	*line;

	buff = malloc(BUFFER_SIZE + 1);
	if (!buff)
		return (NULL);
	n_read = 1;
	while (n_read > 0)
	{
		line = ft_check(strash);
		if (line != NULL)
		{
			free(buff);
			return (line);
		}
		n_read = read(fd, buff, BUFFER_SIZE);
		if (n_read == -1)
		{
			free(buff);
			return (NULL);
		}
		buff[n_read] = '\0';
		if (n_read > 0)
		{
			tmp = *strash;
			*strash = ft_strjoin(*strash, buff);
			free(tmp);
		}
	}
	free(buff);
	if (*strash && **strash != '\0')
	{
		line = ft_strdup(*strash);
		free(*strash);
		*strash = NULL;
		return (line);
	}
	free(*strash);
	*strash = NULL;
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	*strash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!strash)
	{
		strash = ft_strdup("");
		if (!strash)
			return (NULL);
	}
	line = ft_read(fd, &strash);
	if (!line && strash)
	{
		free(strash);
		strash = NULL;
	}
	return (line);
}
