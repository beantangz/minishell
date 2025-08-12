/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 16:16:24 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/12 16:35:51 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "exit_status.h"

void	do_export(t_command *cmd, char ***envp, t_garbage *p)
{
	int	i;

	i = 1;
	if (!cmd->argv[1])
	{
		print_export(*envp);
		return ;
	}
	while (cmd->argv[i])
	{
		if (!is_valid_identifier(cmd->argv[i]))
		{
			ft_putstr_fd("minishell: export: `", STDERR_FILENO);
			ft_putstr_fd(cmd->argv[i], STDERR_FILENO);
			ft_putstr_fd("': not a valid identifier\n", STDERR_FILENO);
			g_exit_status = 1;
		}
		else
			set_env_var(envp, cmd->argv[i], p);
		i++;
	}
}
