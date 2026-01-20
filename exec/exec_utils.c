/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 15:29:38 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/16 19:53:02 by mleineku         ###   ########.fr       */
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

void	run_commands(t_command **c, char ***env, t_garbage **p, t_garbage **g)
{
	int	i;

	i = 0;
	while (c[i])
	{
		if (!c[i]->argv || !c[i]->argv[0])
		{
			i++;
			continue ;
		}
		if (!c[i + 1] && is_builtin_parent(c[i]->argv[0]))
			exec_parent(c[i], env, g);
		else
			launch_command(c, *env, i, p);
		i++;
	}
}

void	exec_pipeline(t_command **c, char ***e, t_garbage **p, t_garbage **g)
{
	prepare_heredocs(c);
	create_pipes(c);
	run_commands(c, e, p, g);
	wait_all(c);
}
