/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 20:43:28 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/16 21:08:52 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cmd.h"
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "exit_status.h"

int	write_str_fd(char *s, int fd)
{
	ssize_t	len;
	ssize_t	ret;

	len = strlen(s);
	ret = write(fd, s, len);
	if (ret == -1)
	{
		perror("minishell: write");
		g_exit_status = 1;
		return (-1);
	}
	return (0);
}

int	write_char_fd(char c, int fd)
{
	if (write(fd, &c, 1) == -1)
	{
		perror("minishell: write");
		g_exit_status = 1;
		return (-1);
	}
	return (0);
}

int	write_echo_args(char **argv, int start)
{
	int	i;

	i = start;
	while (argv[i])
	{
		if (write_str_fd(argv[i], STDOUT_FILENO) == -1)
			return (-1);
		if (argv[i + 1])
			if (write_char_fd(' ', STDOUT_FILENO) == -1)
				return (-1);
		i++;
	}
	return (0);
}

void	do_echo(t_command *cmds)
{
	int	is_n;
	int	start;

	if (!cmds->argv[1])
	{
		write_char_fd('\n', STDOUT_FILENO);
		return ;
	}
	is_n = 0;
	if (strcmp(cmds->argv[1], "-n") == 0)
		is_n = 1;
	start = 1;
	if (is_n)
		start = 2;
	if (write_echo_args(cmds->argv, start) == -1)
		return ;
	if (!is_n)
		write_char_fd('\n', STDOUT_FILENO);
}
