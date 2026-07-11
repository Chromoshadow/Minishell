/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_next_line.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/29 18:34:12 by mlaurent          #+#    #+#             */
/*   Updated: 2025/01/10 15:54:31 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static char	*ft_take_remainder(char *content)
{
	char	*remainder;
	int		i;
	int		j;

	i = 0;
	while (content[i] != '\0' && content[i] != '\n')
		i++;
	if (content[i] == '\0')
	{
		free(content);
		return (NULL);
	}
	remainder = ft_calloc((ft_strlen(content) - i + 1), sizeof(char));
	i++;
	j = 0;
	while (content[i] != '\0')
	{
		remainder[j] = content[i];
		i++;
		j++;
	}
	remainder[j] = '\0';
	free(content);
	return (remainder);
}

static char	*ft_make_line(char *content)
{
	char	*line;
	int		i;

	i = 0;
	if (content[i] == '\0')
		return (NULL);
	while (content[i] != '\0' && content[i] != '\n')
		i++;
	line = ft_calloc(i + 2, sizeof(char));
	i = 0;
	while (content[i] != '\0' && content[i] != '\n')
	{
		line[i] = content[i];
		i++;
	}
	if (content[i] != '\0' && content[i] == '\n')
		line[i++] = '\n';
	return (line);
}

static char	*ft_make_content(char *content, char *buffer)
{
	char	*new_content;

	new_content = ft_strjoin(content, buffer);
	free(content);
	return (new_content);
}

static char	*ft_read_file(int fd, char *content)
{
	char	*buffer;
	int		reader;

	if (content == NULL)
		content = ft_calloc(1, 1);
	buffer = ft_calloc(BUFFER_SIZE + 1, sizeof(char));
	reader = 1;
	while (reader > 0)
	{
		reader = read(fd, buffer, BUFFER_SIZE);
		if (reader == -1)
		{
			free(content);
			free(buffer);
			return (NULL);
		}
		buffer[reader] = '\0';
		content = ft_make_content(content, buffer);
		if (ft_char_in_string(content, '\n') == 1)
			break ;
	}
	free(buffer);
	return (content);
}

char	*ft_get_next_line(int fd)
{
	static char	*content[OPEN_MAX];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	content[fd] = ft_read_file(fd, content[fd]);
	if (content[fd] == NULL)
		return (NULL);
	line = ft_make_line(content[fd]);
	content[fd] = ft_take_remainder(content[fd]);
	return (line);
}
