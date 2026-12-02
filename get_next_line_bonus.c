/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: damuniz <damuniz@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 12:00:49 by damuniz           #+#    #+#             */
/*   Updated: 2026/12/02 10:43:38 by damuniz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*ft_read_stash(int fd, char *stash)
{
	char	*buffer;
	int		bytes;

	bytes = 1;
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		bytes = -1;
	while (bytes > 0 && !ft_strchr(stash, SEP))
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes == -1)
			break ;
		buffer[bytes] = '\0';
		stash = ft_strjoin(stash, buffer);
		if (!stash)
			break ;
	}
	free(buffer);
	if (bytes == -1)
	{
		free(stash);
		return (NULL);
	}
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

char	*get_next_line_bonus(int fd)
{
	static char	*stash[1024];
	char		*line;
	int			has_more;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= 1024)
		return (NULL);
	stash[fd] = ft_read_stash(fd, stash[fd]);
	if (!stash[fd])
		return (NULL);
	line = ft_get_line(stash[fd]);
	if (!line)
	{
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	has_more = stash[fd][ft_strlen(line)] != '\0';
	stash[fd] = ft_new_stash(stash[fd]);
	if (has_more && stash[fd] == NULL)
	{
		free(line);
		return (NULL);
	}
	return (line);
}
/*
#include "get_next_line_bonus.h"
#include <fcntl.h>
#include <stdio.h>
int	main(void)
{
	int		fd1;
	int		fd2;
	char	*l1;
	char	*l2;

	fd1 = open("teste.txt", O_RDONLY);
	fd2 = open("teste2.txt", O_RDONLY);
	if (fd1 < 0 || fd2 < 0)
		return (1);
	while (1)
	{
		l1 = get_next_line_bonus(fd1);
		l2 = get_next_line_bonus(fd2);
		if (!l1 && !l2)
			break ;
		if (l1)
		{
			printf("fd1: %s", l1);
			free(l1);
		}
		if (l2)
		{
			printf("fd2: %s", l2);
			free(l2);
		}
	}
	close(fd1);
	close(fd2);
	return (0);
}
*/
