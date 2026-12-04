/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rhadani <rhadani@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 17:48:04 by rhadani           #+#    #+#             */
/*   Updated: 2026/12/03 15:55:19 by rhadani          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	read_and_save(char **saved, int fd)
{
	char	*buffer;
	ssize_t	bytes_read;

	buffer = malloc(sizeof(char) * BUFFER_SIZE + 1);
	while (!*saved || !ft_strchr(*saved, '\n'))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
			return (-1);
		if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		if (append_data(saved, buffer) == -1)
			return (-1);
	}
	free(buffer);
	return (0);
}

char	*extract_line(char *saved)
{
	char	*line;
	size_t	len;
	size_t	i;

	len = 0;
	while (saved[len] && saved[len] != '\n')
		len++;
	if (saved[len] == '\n')
		len++;
	line = malloc(sizeof(char) * (len + 1));
	if (!line)
		return (NULL);
	i = 0;
	while (i < len)
	{
		line[i] = saved[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

void	free_saved(char **saved)
{
	free(*saved);
	*saved = NULL;
}

char	*get_line(char **saved)
{
	char	*line;
	size_t	line_len;

	if (!*saved || !(*saved)[0])
		return (NULL);
	line = extract_line(*saved);
	if (!line)
		return (NULL);
	line_len = ft_strlen(line);
	if (update_saved(saved, line_len) == -1)
	{
		free(line);
		return (NULL);
	}
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*saved[FD_MAX];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd > FD_MAX)
		return (NULL);
	if (read_and_save(&saved[fd], fd) == -1)
	{
		free_saved(&saved[fd]);
		return (NULL);
	}
	line = get_line(&saved[fd]);
	if (!line)
		free_saved(&saved[fd]);
	return (line);
}
