/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec3.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 03:58:00 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/15 04:12:02 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "exit_status.h"
#include "signals.h"
#include <sys/stat.h>
#include <signal.h>

void	close_unused_pipes(t_command **cmds, int i)
{
	int	j;

	j = 0;
	while (cmds[j])
	{
		if (j != i - 1 && cmds[j]->pipe_fd[0] >= 0)
			close(cmds[j]->pipe_fd[0]);
		if (j != i && cmds[j]->pipe_fd[1] >= 0)
			close(cmds[j]->pipe_fd[1]);
		j++;
	}
}

void	close_fds(t_command *cmd)
{
	if (cmd->fd_in != STDIN_FILENO)
		close(cmd->fd_in);
	if (cmd->fd_out != STDOUT_FILENO)
		close(cmd->fd_out);
	if (cmd->pipe_fd[0] >= 0)
		close(cmd->pipe_fd[0]);
	if (cmd->pipe_fd[1] >= 0)
		close(cmd->pipe_fd[1]);
}

void	handle_redirections(t_command *cmd)
{
	int	fd;

	if (!cmd->use_heredoc && cmd->infile)
	{
		fd = open(cmd->infile, O_RDONLY);
		if (fd == -1)
		{
			perror(cmd->infile);
			exit(1);
		}
		cmd->fd_in = fd;
	}
	if (cmd->outfile)
	{
		if (cmd->append_out)
			fd = open(cmd->outfile, O_WRONLY | O_CREAT | O_APPEND, 0644);
		else
			fd = open(cmd->outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (fd == -1)
		{
			perror(cmd->outfile);
			exit(1);
		}
		cmd->fd_out = fd;
	}
}

int	is_directory(const char *path)
{
	struct stat	sb;

	if (stat(path, &sb) == -1)
		return (0);
	return (S_ISDIR(sb.st_mode));
}

int	is_executable_file(const char *path)
{
	struct stat	sb;

	if (stat(path, &sb) == -1)
		return (0);
	return (S_ISREG(sb.st_mode) && (sb.st_mode & S_IXUSR));
}
