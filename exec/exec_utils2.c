/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 03:47:59 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/16 18:21:27 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "exit_status.h"

char	*get_env(char *name, char **env)
{
	int		i;
	size_t	len;

	len = ft_strlen(name);
	i = 0;
	while (env[i])
	{
		if (ft_strncmp(env[i], name, len) == 0 && env[i][len] == '=')
			return (env[i] + len + 1);
		i++;
	}
	return (NULL);
}

static char	*search_in_paths(char **paths, char *cmd, t_garbage **p)
{
	char	*this_path;
	char	*exxec;
	int		i;

	i = 0;
	while (paths[i])
	{
		this_path = ft_strjoin(paths[i], "/", p);
		exxec = ft_strjoin(this_path, cmd, p);
		if (access(exxec, F_OK | X_OK) == 0)
			return (exxec);
		i++;
	}
	return (NULL);
}

char	*get_path(char *cmd, char **env, t_garbage **p)
{
	char	**path;
	char	*env_path;
	char	*result;

	if (ft_strchr(cmd, '/'))
	{
		if (access(cmd, X_OK) == 0)
			return (cmd);
		else
			return (NULL);
	}
	env_path = get_env("PATH", env);
	if (!env_path)
		return (NULL);
	path = ft_split(env_path, ':', *p);
	if (!path)
		return (NULL);
	result = search_in_paths(path, cmd, p);
	return (result);
}

void	launch_command(t_command **cmds, char **env, int i, t_garbage **p)
{
	cmds[i]->pid = fork();
	if (cmds[i]->pid == 0)
		exec_child(cmds, i, env, p);
	else
	{
		if (cmds[i]->fd_in != STDIN_FILENO)
			close(cmds[i]->fd_in);
		if (cmds[i]->fd_out != STDOUT_FILENO)
			close(cmds[i]->fd_out);
		if (cmds[i]->pipe_fd[1] >= 0)
			close(cmds[i]->pipe_fd[1]);
		if (i > 0 && cmds[i - 1]->pipe_fd[0] >= 0)
			close(cmds[i - 1]->pipe_fd[0]);
	}
}
