/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 17:15:22 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/15 18:20:12 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "exit_status.h"

int	is_var_to_remove(char *env_var, char **vars_to_remove)
{
	int	i;
	int	len;

	i = 0;
	while (vars_to_remove[i])
	{
		len = 0;
		while (vars_to_remove[i][len] && vars_to_remove[i][len] != '=')
			len++;
		if (ft_strncmp(env_var, vars_to_remove[i], len) == 0
			&& (env_var[len] == '=' || env_var[len] == '\0'))
			return (1);
		i++;
	}
	return (0);
}

int	count_env_vars_after_unset(char **env, char **vars_to_remove)
{
	int	count;
	int	i;

	i = 0;
	count = 0;
	while (env[i])
	{
		if (!is_var_to_remove(env[i], vars_to_remove))
			count++;
		i++;
	}
	return (count);
}

void	remove_vars_from_env(char ***envp, char **vars_to_remove, t_garbage **p)
{
	char	**env;
	char	**new_env;
	int		new_count;
	int		i;
	int		j;

	env = *envp;
	new_count = count_env_vars_after_unset(env, vars_to_remove);
	new_env = gc_malloc(sizeof(char *) * (new_count + 1), p);
	i = 0;
	j = 0;
	while (env[i])
	{
		if (!is_var_to_remove(env[i], vars_to_remove))
		{
			new_env[j] = ft_strdup(env[i], p);
			j++;
		}
		i++;
	}
	new_env[j] = NULL;
	*envp = new_env;
}

void	do_unset(t_command *cmd, char ***envp, t_garbage **p)
{
	int	i;

	if (!cmd->argv[1])
		return ;
	i = 1;
	while (cmd->argv[i])
	{
		if (!is_valid_identifier(cmd->argv[i]))
		{
			ft_putstr_fd("minishell: unset: `", STDERR_FILENO);
			ft_putstr_fd(cmd->argv[i], STDERR_FILENO);
			ft_putstr_fd("': not a valid identifier\n", STDERR_FILENO);
			g_exit_status = 1;
		}
		i++;
	}
	remove_vars_from_env(envp, &cmd->argv[1], p);
}
