/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_heredocs.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 03:57:51 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/15 04:00:17 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "exit_status.h"
#include "signals.h"
#include <sys/stat.h>
#include <signal.h>

void	write_heredoc_lines(t_heredoc *hd)
{
	char	*line;

	setup_heredoc_signals();
	while (1)
	{
		line = readline("> ");
		if (!line || heredoc_interrupted())
			break ;
		if (ft_strcmp(line, hd->delimiter) == 0)
			break ;
		write(hd->pipe_fd[1], line, ft_strlen(line));
		write(hd->pipe_fd[1], "\n", 1);
		free(line);
	}
	free(line);
	setup_interactive_signals();
	close(hd->pipe_fd[1]);
}

void	process_single_heredoc(t_heredoc *hd)
{
	if (pipe(hd->pipe_fd) == -1)
	{
		perror("pipe");
		exit(1);
	}
	write_heredoc_lines(hd);
}

void	assign_heredoc_fd(t_command *cmd)
{
	t_heredoc	*hd;

	if (!cmd->use_heredoc)
		return ;
	hd = cmd->heredocs;
	while (hd && hd->next)
		hd = hd->next;
	cmd->fd_in = hd->pipe_fd[0];
}

void	setup_heredoc(t_command *cmd)
{
	t_heredoc	*hd;

	hd = cmd->heredocs;
	while (hd)
	{
		process_single_heredoc(hd);
		hd = hd->next;
	}
	assign_heredoc_fd(cmd);
}
