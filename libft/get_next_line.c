/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/04 10:14:45 by abonnet           #+#    #+#             */
/*   Updated: 2024/12/17 10:54:07 by abonnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static char	*ft_line_finish(char **memory, int end_line, int fd)
{
	char	*line;
	char	*tmp;

	if (*memory[fd] == '\0')
	{
		free(memory[fd]);
		memory[fd] = NULL;
		return (NULL);
	}
	if (end_line == 0)
	{
		line = memory[fd];
		memory[fd] = NULL;
		return (line);
	}
	tmp = ft_substr(memory[fd], end_line, BUFFER_SIZE);
	if (!tmp)
		return (NULL);
	line = ft_substr(memory[fd], 0, end_line);
	free(memory[fd]);
	memory[fd] = tmp;
	return (line);
}

static char	*ft_line_complete(char **memory, char *buffer, char *tmp, int fd)
{
	char	*end_line;
	int		rep;

	end_line = ft_strchr(memory[fd], '\n');
	while (!end_line)
	{
		rep = read(fd, buffer, BUFFER_SIZE);
		if (rep == -1)
		{
			free(memory[fd]);
			memory[fd] = NULL;
			return (NULL);
		}
		if (rep == 0)
			return (ft_line_finish(memory, 0, fd));
		buffer[rep] = '\0';
		tmp = ft_strjoin(memory[fd], buffer);
		free(memory[fd]);
		memory[fd] = NULL;
		if (!tmp)
			return (NULL);
		memory[fd] = tmp;
		end_line = ft_strchr(memory[fd], '\n');
	}
	return (ft_line_finish(memory, end_line - memory[fd] + 1, fd));
}

char	*get_next_line(int fd)
{
	static char	*memory[FD_MAX + 1];
	char		*buffer;
	char		*line;
	char		*tmp;

	if (BUFFER_SIZE <= 0 || fd < 0 || fd > FD_MAX)
		return (NULL);
	buffer = (char *)malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buffer)
		return (NULL);
	if (!memory[fd])
		memory[fd] = ft_strdup("");
	if (!memory[fd])
	{
		free(buffer);
		return (NULL);
	}
	tmp = NULL;
	line = ft_line_complete(memory, buffer, tmp, fd);
	free(buffer);
	return (line);
}
