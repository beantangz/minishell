/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 15:59:30 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/16 18:19:57 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*clean(char **stash, t_garbage **poubelle)
{
	char	*line;
	size_t	i;
	size_t	j;
	char	*rest;

	i = 0;
	j = 0;
	while ((*stash)[i] && (*stash)[i] != '\n')
		i++;
	if ((*stash)[i] == '\n')
		i++;
	line = gc_malloc(i + 1, poubelle);
	if (!line)
		return (NULL);
	while (j < i)
	{
		line[j] = (*stash)[j];
		j++;
	}
	line[j] = '\0';
	rest = ft_strdup(*stash + i, poubelle);
	free(*stash);
	*stash = rest;
	return (line);
}

void	ft_switchup(char **stash, char **buffer, t_garbage **poubelle)
{
	char	*tmp;

	tmp = ft_strdup(*stash, poubelle);
	free(*stash);
	*stash = ft_strjoin(tmp, *buffer, poubelle);
	free(tmp);
	free(*buffer);
}

int	tchek(int fd, char **stash)
{
	if (fd < 0 || fd > OPEN_MAX || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
	{
		free(*stash);
		*stash = NULL;
		return (0);
	}
	return (1);
}
