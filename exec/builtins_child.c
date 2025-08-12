/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_child.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 16:05:41 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/12 16:07:01 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "exit_status.h"


int	is_builtin(char *str)
{
	if (ft_strcmp(str, "echo") == 0)
		return (0);
	if (ft_strcmp(str, "pwd") == 0)
		return (1);
	return (-1);
}

void	do_echo(t_command *cmds)
{
	int		i;
	int		is_n;

	is_n = ft_strcmp(cmds->argv[1], "-n");
	i = 0;
	if (is_n == 0)
		i++;
	ft_putstr_fd(cmds->argv[i + 1], STDOUT_FILENO);
	if (is_n != 0)
		ft_putchar_fd('\n', STDOUT_FILENO);
}

void	do_pwd(void)
{
	char	cwd[4096];

	if (getcwd(cwd, sizeof(cwd)) != NULL)
	{
		ft_putstr_fd(cwd, STDOUT_FILENO);
		ft_putstr_fd("\n", STDOUT_FILENO);
	}
	else
		perror("pwd");
}

void	exec_builtin(t_command *cmds)
{
	if (ft_strcmp(cmds->argv[0], "echo") == 0)
		do_echo(cmds);
	if (ft_strcmp(cmds->argv[0], "pwd") == 0)
		do_pwd();
	exit(0);
}
