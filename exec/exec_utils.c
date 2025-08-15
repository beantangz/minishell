/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 15:29:38 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/15 03:51:06 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "exit_status.h"

void	wait_all(t_command **cmds)
{
	int	i;
	int	status;

	i = 0;
	while (cmds[i])
	{
		if (cmds[i]->pid > 0)
		{
			waitpid(cmds[i]->pid, &status, 0);
			if (cmds[i + 1] == NULL)
			{
				if (WIFEXITED(status))
					g_exit_status = WEXITSTATUS(status);
				else if (WIFSIGNALED(status))
					g_exit_status = 128 + WTERMSIG(status);
			}
		}
		i++;
	}
}

void	prepare_heredocs(t_command **cmds)
{
	int	i;

	i = 0;
	while (cmds[i])
	{
		setup_heredoc(cmds[i]);
		i++;
	}
}

void	create_pipes(t_command **cmds)
{
	int	i;

	i = 0;
	while (cmds[i + 1])
	{
		if (pipe(cmds[i]->pipe_fd) == -1)
		{
			perror("pipe");
			exit(1);
		}
		if (cmds[i]->fd_out == STDOUT_FILENO)
			cmds[i]->fd_out = cmds[i]->pipe_fd[1];
		if (cmds[i + 1]->fd_in == STDIN_FILENO)
			cmds[i + 1]->fd_in = cmds[i]->pipe_fd[0];
		i++;
	}
}

void	run_commands(t_command **cmds, char ***env, t_garbage *p)
{
	int	i;

	i = 0;
	while (cmds[i])
	{
		if (!cmds[i]->argv || !cmds[i]->argv[0])
		{
			i++;
			continue ;
		}
		if (!cmds[i + 1] && is_builtin_parent(cmds[i]->argv[0]))
			exec_parent(cmds[i], env, p);
		else
			launch_command(cmds, *env, i, p);
		i++;
	}
}

void	exec_pipeline(t_command **cmds, char ***env, t_garbage *p)
{
	prepare_heredocs(cmds);
	create_pipes(cmds);
	run_commands(cmds, env, p);
	wait_all(cmds);
}
