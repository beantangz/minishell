/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_parent.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 16:05:39 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/16 21:05:02 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "exit_status.h"

char	*get_env_var(char *name, char **env)
{
	int	len;
	int	i;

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

char	*get_cd_path(t_command *cmds, char **env, t_garbage **p)
{
	char	*home;
	char	*path;
	char	*tmp;

	if (!cmds->argv[1] || cmds->argv[1][0] == '~')
	{
		home = get_env_var("HOME", env);
		if (!home)
			return (NULL);
		if (cmds->argv[1])
		{
			tmp = cmds->argv[1] + 1;
			path = ft_strjoin(home, tmp, p);
		}
		else
			path = home;
	}
	else
		path = cmds->argv[1];
	return (path);
}

void	do_cd(t_command *cmds, char **env, t_garbage **p)
{
	char	*path;

	path = get_cd_path(cmds, env, p);
	if (!path)
	{
		write(2, "minishell: cd: HOME not set\n", 28);
		g_exit_status = 1;
		return ;
	}
	if (chdir(path) == -1)
	{
		perror("minishell: cd");
		g_exit_status = 1;
		return ;
	}
	g_exit_status = 0;
}

int	is_builtin_parent(char *cmd)
{
	return (ft_strcmp(cmd, "cd") == 0
		|| ft_strcmp(cmd, "export") == 0
		|| ft_strcmp(cmd, "unset") == 0
		|| ft_strcmp(cmd, "exit") == 0
		|| ft_strcmp(cmd, "env") == 0
		|| ft_strcmp(cmd, "exit") == 0);
}

void	exec_parent(t_command *cmd, char ***env, t_garbage **p)
{
	if (ft_strcmp(cmd->argv[0], "cd") == 0)
		do_cd(cmd, *env, p);
	if (ft_strcmp(cmd->argv[0], "export") == 0)
		do_export(cmd, env, p);
	if (ft_strcmp(cmd->argv[0], "unset") == 0)
		do_unset(cmd, env, p);
	if (ft_strcmp(cmd->argv[0], "env") == 0)
		do_env(*env);
	if (ft_strcmp(cmd->argv[0], "exit") == 0)
		do_exit(p);
}
