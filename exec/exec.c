/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 15:28:06 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/16 22:46:10 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "exit_status.h"
#include "signals.h"
#include <sys/stat.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

void	setup_child_io(t_command **cmds, int i)
{
	handle_redirections(cmds[i]);
	if (cmds[i]->fd_in != STDIN_FILENO)
		dup2(cmds[i]->fd_in, STDIN_FILENO);
	if (cmds[i]->fd_out != STDOUT_FILENO)
		dup2(cmds[i]->fd_out, STDOUT_FILENO);
}

void	close_child_pipes(t_command **cmds, int i)
{
	if (cmds[i]->pipe_fd[0] >= 0)
		close(cmds[i]->pipe_fd[0]);
	if (cmds[i]->pipe_fd[1] >= 0)
		close(cmds[i]->pipe_fd[1]);
	if (i > 0 && cmds[i - 1]->pipe_fd[0] >= 0)
		close(cmds[i - 1]->pipe_fd[0]);
	close_unused_pipes(cmds, i);
}

void	exit_error(const char *msg, const char *detail, int code)
{
	if (detail)
	{
		write(STDERR_FILENO, "minishell: ", 11);
		write(STDERR_FILENO, detail, strlen(detail));
		write(STDERR_FILENO, ": ", 2);
		write(STDERR_FILENO, msg, strlen(msg));
		write(STDERR_FILENO, "\n", 1);
	}
	else
	{
		write(STDERR_FILENO, "minishell: ", 11);
		write(STDERR_FILENO, msg, strlen(msg));
		write(STDERR_FILENO, "\n", 1);
	}
	exit(code);
}

void	run_command(t_command *cmd, char **env, t_garbage **p)
{
	char	*cmd_path;

	if (!cmd->argv[0] || cmd->argv[0][0] == '\0')
		exit_error("command not found", cmd->argv[0], 127);
	if (is_builtin(cmd->argv[0]) != -1)
		exec_builtin(cmd);
	cmd_path = get_path(cmd->argv[0], env, p);
	if (!cmd_path)
		exit_error("command not found", cmd->argv[0], 127);
	if (is_directory(cmd_path))
		exit_error("Is a directory", cmd_path, 126);
	if (!is_executable_file(cmd_path))
		exit_error("Permission denied", cmd_path, 126);
	execve(cmd_path, cmd->argv, env);
	write(STDERR_FILENO, "minishell: execve failed: ", 26);
	write(STDERR_FILENO, strerror(errno), strlen(strerror(errno)));
	write(STDERR_FILENO, "\n", 1);
	exit(127);
}

void	exec_child(t_command **cmds, int i, char **env, t_garbage **p)
{
	if (!cmds[i] || !cmds[i]->argv || !cmds[i]->argv[0])
		exit(0);
	setup_child_io(cmds, i);
	close_child_pipes(cmds, i);
	run_command(cmds[i], env, p);
}
