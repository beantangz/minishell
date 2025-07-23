/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_exit_status.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 23:41:39 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/23 15:05:13 by hsebiane         ###   ########.fr       */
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
	pos = ft_strnstr(str, "$?", ft_strlen(str));
	if (!pos)
		return (str);
	exit_str = gc_malloc(12, &poubelle);
	if (!exit_str)
		return (NULL);
	sprintf(exit_str, "%d", g_exit_status);
	len_before = pos - str;
	res = gc_malloc(strlen(str) - 2 + ft_strlen(exit_str) + 1, &poubelle);
	if (!res)
		return (NULL);
	ft_strlcpy(res, str, len_before);
	ft_strlcpy(res + len_before, exit_str, ft_strlen(exit_str) + 1);
	ft_strlcpy(res + len_before + strlen(exit_str), pos + 2, ft_strlen(pos + 2)
		+ 1);
	return (res);
}
#include "expansion.h"

char	*expand_env_variables(char *str, t_garbage *poubelle)
{
	char	*res;
	char	var_name[256];
	char	*value;
	int		i;
	int		j;
	int		k;
	int		len;

	i = 0;
	j = 0;
	res = gc_malloc(10000, &poubelle);
	if (!res)
		return (NULL);
	while (str[i])
	{
		if (str[i] == '$' && str[i + 1] && (ft_isalpha(str[i + 1]) || str[i
				+ 1] == '_'))
		{
			i++;
			k = 0;
			while (str[i] && (ft_isalnum(str[i]) || str[i] == '_') && k < 255)
				var_name[k++] = str[i++];
			var_name[k] = '\0';
			value = getenv(var_name);
			if (value)
			{
				len = ft_strlen(value);
				ft_strlcpy(&res[j], value, len + 1);
				j += len;
			}
		}
		else
		{
			res[j++] = str[i++];
		}
	}
	res[j] = '\0';
	return (res);
}

void	expand_all_variables(t_command **commands, t_garbage **poubelle)
{
	char	*tmp;
	int		i;
	int		j;

	i = 0;
	while (commands && commands[i])
	{
		j = 0;
		while (commands[i]->argv && commands[i]->argv[j])
		{
			tmp = expand_exit_status(commands[i]->argv[j], *poubelle);
			tmp = expand_env_variables(tmp, *poubelle);
			if (tmp != commands[i]->argv[j])
			{
				free(commands[i]->argv[j]);
				commands[i]->argv[j] = tmp;
			}
			j++;
		}
		i++;
	}
}
