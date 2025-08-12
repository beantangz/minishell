/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 15:28:06 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/13 01:27:13 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "exit_status.h"
#include "signals.h"
#include <sys/stat.h>
#include <signal.h>

void	setup_heredoc(t_command *cmd)
{
	t_heredoc	*hd;
	pid_t		pid;
	int			status;
	char *line;
	
	struct sigaction	old_int;
	struct sigaction	old_quit;
	
	hd = cmd->heredocs;
	while (hd)
	{
		if (pipe(hd->pipe_fd) == -1)
		{
			perror("pipe");
			exit(1);
		}
		save_interactive_handlers(&old_int, &old_quit);
		pid = fork();
		if (pid == -1)
		{
			perror("fork");
			restore_interactive_handlers(&old_int, &old_quit);
			exit(1);
		}
		if (pid == 0)
		{
			setup_heredoc_child_signals();
			close(hd->pipe_fd[0]);
			while (1)
			{
				line = readline("> ");
				if (!line || ft_strcmp(line, hd->delimiter) == 0)
				{
					free(line);
					break ;
				}
				write(hd->pipe_fd[1], line, ft_strlen(line));
				write(hd->pipe_fd[1], "\n", 1);
				free(line);
			}
			close(hd->pipe_fd[1]);
			exit(0);
		}
		close(hd->pipe_fd[1]);
		waitpid(pid, &status, 0);
		restore_interactive_handlers(&old_int, &old_quit);
		if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
		{
			g_exit_status = 130;
			cmd->fd_in = -1;
			return;
		}
		hd = hd->next;
	}
	if (cmd->use_heredoc)
	{
		hd = cmd->heredocs;
		while (hd && hd->next)
			hd = hd->next;
		cmd->fd_in = hd->pipe_fd[0];
	}
}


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


void	exec_child(t_command **cmds, int i, char **env, t_garbage *p)
{
	char	*cmd_path;

	handle_redirections(cmds[i]);
	if (cmds[i]->fd_in != STDIN_FILENO)
		dup2(cmds[i]->fd_in, STDIN_FILENO);
	if (cmds[i]->fd_out != STDOUT_FILENO)
		dup2(cmds[i]->fd_out, STDOUT_FILENO);
	if (cmds[i]->pipe_fd[0] >= 0)
		close(cmds[i]->pipe_fd[0]);
	if (cmds[i]->pipe_fd[1] >= 0)
		close(cmds[i]->pipe_fd[1]);
	if (i > 0 && cmds[i - 1]->pipe_fd[0] >= 0)
		close(cmds[i - 1]->pipe_fd[0]);
	close_unused_pipes(cmds, i);
	if (!cmds[i]->argv || !cmds[i]->argv[0])
		exit(0);
	cmd_path = get_path(cmds[i]->argv[0], env, p);
	if (is_builtin(cmds[i]->argv[0]) != -1)
		exec_builtin(cmds[i]);
	if (!cmd_path)
	{
		fprintf(stderr, "minishell: %s: command not found\n", cmds[i]->argv[0]);
		exit(127);
	}
	if (is_directory(cmd_path))
	{
		fprintf(stderr, "minishell: %s: Is a directory\n", cmd_path);
		exit(126);
	}
	if (!is_executable_file(cmd_path))
	{
		fprintf(stderr, "minishell: %s: Permission denied\n", cmd_path);
		exit(126);
	}
	setup_exec_signals();
	execve(cmd_path, cmds[i]->argv, env);
	perror("execve");
	exit(127);
}
