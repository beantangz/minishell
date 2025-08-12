/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 17:15:22 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/12 19:16:01 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "exit_status.h"

int	count_env_vars(char **env, char **argv)
{
	int	count;
	int	i;

	i = 0;
	count = 0;
	while(argv[i])
		i++;
	while (env[count])
		count++;
	return (count - i - 1);
}

void	free_and_copy_env(char **env, char **new_env, char *var, int len)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (env[i])
	{
		if (!(ft_strncmp(env[i], var, len) == 0 && env[i][len] == '\0'))
		{
			new_env[j] = env[i];
			j++;
		}
		i++;
	}
	new_env[j] = NULL;
}

void	remove_env_var(char ***envp, char *var, t_command *cmd, t_garbage *p)
{
	int		len;
	int		count;
	char	**env;
	char	**new_env;

	env = *envp;
	len = 0;
	while (var[len] && var[len] != '=')
		len++;
	count = count_env_vars(env, cmd->argv);
	printf("%d", count);
	new_env = gc_malloc(sizeof(char *) * (count + 1), &p);
	free_and_copy_env(env, new_env, var, len);
	*envp = new_env;
}

void	do_unset(t_command *cmd, char ***envp, t_garbage *p)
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
		else
			remove_env_var(envp, cmd->argv[i], cmd, p);
		i++;
	}
}

