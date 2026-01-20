/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 16:19:47 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/16 17:48:58 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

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

void	add_new_var(char ***envp, const char *var, t_garbage **p)
{
	int		i;
	char	**env;
	char	**new_env;

	env = *envp;
	i = 0;
	while (env[i])
		i++;
	new_env = gc_malloc(sizeof(char *) * (i + 2), p);
	if (!new_env)
		return ;
	i = 0;
	while (env[i])
	{
		new_env[i] = ft_strdup(env[i], p);
		i++;
	}
	new_env[i] = ft_strdup(var, p);
	new_env[i + 1] = NULL;
	*envp = new_env;
}

static int	env_size(char **env)
{
	int	i;

	i = 0;
	while (env[i])
		i++;
	return (i);
}

static char	**rebuild_env_with_update(char **env, int idx,
	const char *var, t_garbage **p)
{
	int		i;
	int		size;
	char	**new_env;

	size = env_size(env);
	new_env = gc_malloc(sizeof(char *) * (size + 1), p);
	if (!new_env)
		return (NULL);
	i = 0;
	while (env[i])
	{
		if (i == idx)
			new_env[i] = ft_strdup(var, p);
		else
			new_env[i] = ft_strdup(env[i], p);
		i++;
	}
	new_env[i] = NULL;
	return (new_env);
}

void	set_env_var(char ***envp, const char *var, t_garbage **p)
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
		*envp = rebuild_env_with_update(env, idx, var, p);
	else
		add_new_var(envp, var, p);
}
