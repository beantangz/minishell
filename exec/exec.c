/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 15:28:06 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/15 04:08:39 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "exit_status.h"
#include "signals.h"
#include <sys/stat.h>
#include <signal.h>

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

void	exit_error(const char *msg, char *detail, int code)
{
	if (detail)
		fprintf(stderr, "minishell: %s: %s\n", detail, msg);
	else
		fprintf(stderr, "minishell: %s\n", msg);
	exit(code);
}

void	run_command(t_command *cmd, char **env, t_garbage *p)
{
	char	*cmd_path;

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
	perror("execve");
	exit(127);
}

void	exec_child(t_command **cmds, int i, char **env, t_garbage *p)
{
	if (!cmds[i] || !cmds[i]->argv || !cmds[i]->argv[0])
		exit(0);
	setup_child_io(cmds, i);
	close_child_pipes(cmds, i);
	run_command(cmds[i], env, p);
}
