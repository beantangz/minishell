/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_exit_status.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 23:41:39 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/23 00:06:51 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expansion.h"

extern int	g_exit_status;

char	*expand_exit_status(char *str, t_garbage *poubelle)
{
	char	*res;
	char	*exit_str;
	char	*pos;
	int		len_before;

	if (!str)
		return (NULL);
	pos = strstr(str, "$?");
	if (!pos)
		return (str);
	exit_str = gc_malloc(12, &poubelle);
	if (!exit_str)
		return (NULL);
	sprintf(exit_str, "%d", g_exit_status);
	len_before = pos - str;
	res = gc_malloc(strlen(str) - 2 + strlen(exit_str) + 1, &poubelle);
	if (!res)
		return (NULL);
	strncpy(res, str, len_before);
	strcpy(res + len_before, exit_str);
	strcpy(res + len_before + strlen(exit_str), pos + 2);
	return (res);
}

void	expand_all_exit_status(t_command **commands, t_garbage **poubelle)
{
	char	*new_arg;

	int i, j;
	i = 0;
	while (commands && commands[i])
	{
		j = 0;
		while (commands[i]->argv && commands[i]->argv[j])
		{
			new_arg = expand_exit_status(commands[i]->argv[j], *poubelle);
			if (new_arg != commands[i]->argv[j])
			{
				free(commands[i]->argv[j]);
				commands[i]->argv[j] = new_arg;
			}
			j++;
		}
		i++;
	}
}
