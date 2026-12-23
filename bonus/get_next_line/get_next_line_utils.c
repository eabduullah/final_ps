/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eabdulla <eabdulla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 18:02:15 by eabdulla          #+#    #+#             */
/*   Updated: 2026/12/22 09:37:18 by eabdulla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s && s[i])
		i++;
	return (i);
}

char	*ft_strchr(const char *s, int c)
{
	if (!s)
		return (NULL);
	while (*s)
	{
		if (*s == (char)c)
			return ((char *)s);
		s++;
	}
	if (*s == (char)c)
		return ((char *)s);
	return (NULL);
}

char	*ft_strjoin(char *holder, char *buffer)
{
	char	*new;
	size_t	i;
	size_t	j;

	if (!buffer)
		return (NULL);
	if (!holder)
		holder = ft_substr("", 0, 0);
	if (!holder)
		return (NULL);
	new = malloc(ft_strlen(holder) + ft_strlen(buffer) + 1);
	if (!new)
		return (free(holder), NULL);
	i = -1;
	while (holder[++i])
		new[i] = holder[i];
	j = 0;
	while (buffer[j])
	{
		new[i + j] = buffer[j];
		j++;
	}
	new[i + j] = '\0';
	return (free(holder), new);
}

char	*ft_substr(char *s, unsigned int start, size_t len)
{
	char	*substr;
	size_t	s_len;
	size_t	i;

	if (!s)
		return (NULL);
	s_len = ft_strlen(s);
	if (start >= s_len)
	{
		substr = malloc(1);
		if (!substr)
			return (NULL);
		return (substr[0] = '\0', substr);
	}
	if (len > s_len - start)
		len = s_len - start;
	substr = malloc(len + 1);
	if (!substr)
		return (NULL);
	i = -1;
	while (++i < len && s[start + i])
		substr[i] = s[start + i];
	return (substr[i] = '\0', substr);
}
