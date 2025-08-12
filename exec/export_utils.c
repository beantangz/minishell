/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 16:19:47 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/12 16:41:05 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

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

int	var_exists(char **env, const char *var, size_t len)
{
	int	i;

	i = 0;
	while (env[i])
	{
		if (ft_strncmp(env[i], var, len) == 0 && env[i][len] == '=')
			return (i);
		i++;
	}
	return (-1);
}

void	add_new_var(char ***envp, const char *var, t_garbage *p)
{
	int		i;
	char	**env;
	char	**new_env;

	env = *envp;
	i = 0;
	while (env[i])
		i++;
	new_env = gc_malloc(sizeof(char *) * (i + 2), &p);
	if (!new_env)
		return ;
	i = 0;
	while (env[i])
	{
		new_env[i] = env[i];
		i++;
	}
	new_env[i] = ft_strdup(var, p);
	new_env[i + 1] = NULL;
	*envp = new_env;
}

void	set_env_var(char ***envp, const char *var, t_garbage *p)
{
	char	**env;
	size_t	len;
	int		idx;

	env = *envp;
	len = 0;
	while (var[len] && var[len] != '=')
		len++;
	idx = var_exists(env, var, len);
	if (idx != -1)
	{
		free(env[idx]);
		env[idx] = ft_strdup(var, p);
		return ;
	}
	add_new_var(envp, var, p);
}
