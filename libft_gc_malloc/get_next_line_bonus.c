/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 15:58:54 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/16 18:20:51 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	linefinished(char *str)
{
	while (*str)
	{
		if (*str == '\n')
			return (1);
		str++;
	}
	return (0);
}

char	*readfile(int fd, char **stash, t_garbage **poubelle)
{
	char	*buffer;
	size_t	bytesread;

	while (linefinished(*stash) != 1)
	{
		buffer = gc_malloc(BUFFER_SIZE + 1, poubelle);
		if (!buffer)
			return (NULL);
		bytesread = read(fd, buffer, BUFFER_SIZE);
		buffer[bytesread] = '\0';
		if (bytesread <= 0)
		{
			free(buffer);
			return (NULL);
		}
		ft_switchup(stash, &buffer, poubelle);
	}
	return (*stash);
}

void	clean_fd(char **stash)
{
	int	fd;

	fd = 0;
	while (fd < OPEN_MAX)
	{
		if (stash[fd])
		{
			free(stash[fd]);
			stash[fd] = (NULL);
		}
		fd++;
	}
}

char	*get_next_line(int fd, t_garbage **p)
{
	static char	*stash[OPEN_MAX];
	char		*line;

	if (tchek(fd, &stash[fd]) == 0)
		return (NULL);
	if (!stash[fd])
		stash[fd] = ft_strdup("", p);
	if (!readfile(fd, &stash[fd], p) || !*stash[fd] || !stash[fd])
	{
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	line = clean(&stash[fd], p);
	if (!line)
	{
		free(stash[fd]);
		stash[fd] = NULL;
	}
	clean_fd(stash);
	return (line);
}
/*

#include <fcntl.h>
#include <stdio.h>

int	main()
{
	int fd = open("test.txt", O_RDONLY);
	int fd2 = open("test2.txt", O_RDONLY);

	char *line = get_next_line(fd);
	char *line2 = get_next_line(fd2);
	while ((line != NULL) || (line2 != NULL))
	{
		printf("%s%s",line, line2);
		free(line);
		free(line2);
		line = get_next_line(fd);
		line2 = get_next_line(fd2);
	}
	close(fd);
	close(fd2);
	return(0);
}*/
