/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 19:29:48 by mleineku          #+#    #+#             */
/*   Updated: 2025/08/15 20:15:38 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "exit_status.h"

void	print_env(char **env)
{
	int	i;

	i = 0;
	while (env[i])
	{
		if (env[i][0] != '\0')
		{
			ft_putstr_fd(env[i], STDOUT_FILENO);
			ft_putchar_fd('\n', STDOUT_FILENO);
		}
		i++;
	}
}

void	do_env(char **env)
{
	print_env(env);
	g_exit_status = 0;
}

void	do_exit(t_garbage **poubelle)
{
	ft_putstr_fd("exit\n", STDOUT_FILENO);
	cleanup_and_exit(poubelle, g_exit_status);
}
