/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_exit_status.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 23:41:39 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/16 19:33:47 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exit_status.h"
#include "expansion.h"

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

static int	copy_env_value(char *res, int j, char *var_name)
{
	char	*value;
	int		len;

	value = getenv(var_name);
	if (!value)
		return (j);
	len = ft_strlen(value);
	ft_strlcpy(&res[j], value, len + 1);
	return (j + len);
}

static int	parse_var_name(const char *str, int *i, char *var_name)
{
	int	k;

	k = 0;
	while (str[*i] && (ft_isalnum(str[*i]) || str[*i] == '_') && k < 255)
		var_name[k++] = str[(*i)++];
	var_name[k] = '\0';
	return (k);
}

char	*expand_env_variables(char *str, t_garbage **poubelle)
{
	char	res[10000];
	char	var_name[256];
	int		i;
	int		j;

	i = 0;
	j = 0;
	while (str[i])
	{
		if (str[i] == '$' && str[i + 1]
			&& (ft_isalpha(str[i + 1]) || str[i + 1] == '_'))
		{
			i++;
			parse_var_name(str, &i, var_name);
			j = copy_env_value(res, j, var_name);
		}
		else
			res[j++] = str[i++];
	}
	res[j] = '\0';
	return (ft_strdup(res, poubelle));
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
			tmp = expand_env_variables(tmp, poubelle);
			if (tmp != commands[i]->argv[j])
				commands[i]->argv[j] = tmp;
			j++;
		}
		i++;
	}
}
