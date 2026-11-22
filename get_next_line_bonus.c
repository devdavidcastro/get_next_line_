/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damuniz <damuniz@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 12:00:49 by damuniz           #+#    #+#             */
/*   Updated: 2026/11/22 12:21:18 by damuniz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*ft_read_stash(int fd, char *stash)
{
	char	*buffer;
	int		bytes;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	bytes = 1;
	while (bytes > 0 && !ft_strchr(stash, SEP))
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes == -1)
		{
			free(buffer);
			free(stash);
			return (NULL);
		}
		buffer[bytes] = '\0';
		if (bytes == 0)
			break ;
		stash = ft_strjoin(stash, buffer);
		if (!stash)
			break ;
	}
	free(buffer);
	return (stash);
}

static char	*ft_get_line(char *stash)
{
	int		i;
	char	*arr;

	if (!stash || stash[0] == '\0')
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != SEP)
		i++;
	if (stash[i] == SEP)
		i++;
	arr = ft_substr(stash, 0, i);
	return (arr);
}

static char	*ft_new_stash(char *stash)
{
	int		i;
	char	*arr;

	if (!stash || stash[0] == '\0')
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != SEP)
		i++;
	if (stash[i] != SEP || stash[i + 1] == '\0')
	{
		free(stash);
		return (NULL);
	}
	i++;
	arr = ft_substr(stash, i, (ft_strlen(stash) - i));
	free(stash);
	return (arr);
}

char	*get_next_line(int fd)
{
	static char	*stash[1024];
	char		*line;

	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	stash[fd] = ft_read_stash(fd, stash[fd]);
	if (!stash[fd])
		return (NULL);
	line = ft_get_line(stash[fd]);
	if (!line)
		return (NULL);
	stash[fd] = ft_new_stash(stash[fd]);
	return (line);
}
/*
int	main(int argc, char **argv)
{
	int		fd[1024];
	char	*line;
	int		i;
	int		open_fds;

	if (argc < 2 || argc > 1025)
		return (0);
	i = 0;
	while (i < argc - 1int	main(int argc, char **argv)
{
	int		fd;
	char	*line;

	if (argc < 2)
		return (0);
	fd = open(argv[1], O_RDONLY);
	if (fd == -1)
		return (0);
	line = get_next_line(fd);
	while (line != NULL)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
})
	{
		fd[i] = open(argv[i + 1], O_RDONLY);
		if (fd[i] == -1)
			return (1);
		i++;
	}
	open_fds = argc - 1;
	while (open_fds > 0)
	{
		i = 0;
		while (i < argc - 1)
		{
			if (fd[i] != -1)
			{
				line = get_next_line(fd[i]);
				if (!line)
				{
					close(fd[i]);
					fd[i] = -1;
					open_fds--;
				}
				else
				{
					printf("%s", line);
					free(line);
				}
			}
			i++;
		}
	}
	return (0);
}*/