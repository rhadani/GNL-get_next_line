/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rhadani <rhadani@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 17:38:07 by rhadani           #+#    #+#             */
/*   Updated: 2026/11/29 17:48:27 by rhadani          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*result;
	size_t	i;
	size_t	j;

	if (!s1 || !s2)
		return (NULL);
	result = malloc(sizeof(char) * (ft_strlen(s1) + ft_strlen(s2) + 1));
	if (!result)
		return (NULL);
	i = 0;
	while (s1[i])
	{
		result[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j])
	{
		result[i + j] = s2[j];
		j++;
	}
	result[i + j] = '\0';
	return (result);
}

char	*ft_strchr(const char *s, int c)
{
	while (*s)
	{
		if (*s == (char)c)
			return ((char *)s);
		s++;
	}
	if ((char)c == '\0')
		return ((char *)s);
	return (NULL);
}

int	append_data(char **saved, char *buffer)
{
	char	*temp;

	if (!saved && !buffer)
		return (-1);
	if (*saved == NULL)
		temp = ft_strjoin("", buffer);
	else
		temp = ft_strjoin(*saved, buffer);
	if (!temp)
		return (-1);
	free(*saved);
	*saved = temp;
	return (0);
}

int	update_saved(char **saved, size_t line_len)
{
	char	*new_saved;
	size_t	len;
	size_t	i;

	len = ft_strlen(*saved + line_len);
	if (len == 0)
	{
		free_saved(saved);
		return (0);
	}
	new_saved = malloc(sizeof(char) * (len + 1));
	if (!new_saved)
		return (-1);
	i = 0;
	while (i < len)
	{
		new_saved[i] = (*saved)[line_len + i];
		i++;
	}
	new_saved[i] = '\0';
	free(*saved);
	*saved = new_saved;
	return (0);
}
