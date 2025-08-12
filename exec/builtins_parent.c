/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_parent.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 16:05:39 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/12 19:40:48 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "exit_status.h"

void	do_cd(t_command *cmds)
{
	if (!cmds->argv[1])
	{
		printf("cd: missing argument\n");
		return;
	}
	if (chdir(cmds->argv[1]) == -1)
	{
		perror("cd");
	}
}


int is_builtin_parent(char *cmd)
{
	return (ft_strcmp(cmd, "cd") == 0
		|| ft_strcmp(cmd, "export") == 0
		|| ft_strcmp(cmd, "unset") == 0
		|| ft_strcmp(cmd, "exit") == 0
		|| ft_strcmp(cmd, "env") == 0
		|| ft_strcmp(cmd, "exit") == 0);
}

void	exec_parent(t_command *cmd, char ***env, t_garbage *p)
{
	if (ft_strcmp(cmd->argv[0], "cd") == 0)
		do_cd(cmd);
	if (ft_strcmp(cmd->argv[0], "export") == 0)
		do_export(cmd, env, p);
	if (ft_strcmp(cmd->argv[0], "unset") == 0)
		do_unset(cmd, env, p);
	if (ft_strcmp(cmd->argv[0], "env") == 0)
		do_env(*env);
	if (ft_strcmp(cmd->argv[0], "exit") == 0)
		do_exit();
}
