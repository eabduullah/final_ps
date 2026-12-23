/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaboulka <jaboulka@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 09:36:00 by eabdulla          #+#    #+#             */
/*   Updated: 2026/12/23 18:48:56 by jaboulka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*extract_line(char *holder)
{
	char	*line;
	size_t	i;

	if (!holder || !holder[0])
		return (NULL);
	i = 0;
	while (holder[i] && holder[i] != '\n')
		i++;
	if (holder[i] == '\n')
		i++;
	line = ft_substr(holder, 0, i);
	return (line);
}

static char	*update_holder(char *holder)
{
	char	*new_holder;
	size_t	i;

	if (!holder)
		return (NULL);
	i = 0;
	while (holder[i] && holder[i] != '\n')
		i++;
	if (!holder[i] || (i + 1) == ft_strlen(holder))
		return (free(holder), NULL);
	new_holder = ft_substr(holder, i + 1, ft_strlen(holder) - (i + 1));
	free(holder);
	return (new_holder);
}

static char	*cleaner(char *buffer, char *holder)
{
	if (buffer)
		free(buffer);
	if (holder)
		free(holder);
	return (NULL);
}

static char	*read_to_holder(int fd, char *holder)
{
	char	*buffer;
	ssize_t	bytes_read;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (cleaner(NULL, holder));
	bytes_read = 1;
	while (!ft_strchr(holder, '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
			return (cleaner(buffer, holder));
		if (bytes_read > 0)
		{
			buffer[bytes_read] = '\0';
			holder = ft_strjoin(holder, buffer);
			if (!holder)
				return (cleaner(buffer, NULL));
		}
	}
	free(buffer);
	return (holder);
}

char	*get_next_line(int fd)
{
	static char	*holder;
	char		*line;

	if (BUFFER_SIZE <= 0 || fd < 0)
	{
		if (holder)
		{
			free(holder);
			holder = NULL;
		}
		return (NULL);
	}
	holder = read_to_holder(fd, holder);
	if (!holder)
		return (NULL);
	line = extract_line(holder);
	if (!line)
	{
		free(holder);
		holder = NULL;
		return (NULL);
	}
	holder = update_holder(holder);
	return (line);
}
