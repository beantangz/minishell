/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 16:16:24 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/16 19:52:18 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "exit_status.h"

int	is_valid_identifier(const char *str)
{
	int	i;

	i = 0;
	if (!str || (!ft_isalpha(str[0]) && str[0] != '_'))
		return (0);
	while (str[i] && str[i] != '=')
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

void	print_export(char **env)
{
	int	i;

	i = 0;
	while (env[i])
	{
		ft_putstr_fd("declare -x ", STDOUT_FILENO);
		ft_putstr_fd(env[i], STDOUT_FILENO);
		ft_putchar_fd('\n', STDOUT_FILENO);
		i++;
	}
}

char	*normalize_var(char *var, t_garbage **p)
{
	if (!ft_strchr(var, '='))
		return (ft_strjoin(var, "=", p));
	return (ft_strdup(var, p));
}

void	process_export_arg(char *arg, char ***envp, t_garbage **p)
{
	char	*normalized;

	if (!is_valid_identifier(arg))
	{
		ft_putstr_fd("minishell: export: `", STDERR_FILENO);
		ft_putstr_fd(arg, STDERR_FILENO);
		ft_putstr_fd("': not a valid identifier\n", STDERR_FILENO);
		g_exit_status = 1;
		return ;
	}
	normalized = normalize_var(arg, p);
	set_env_var(envp, normalized, p);
}

void	do_export(t_command *cmd, char ***envp, t_garbage **p)
{
	int	i;

	if (!cmd->argv[1])
	{
		print_export(*envp);
		return ;
	}
	i = 1;
	while (cmd->argv[i])
	{
		process_export_arg(cmd->argv[i], envp, p);
		i++;
	}
}
