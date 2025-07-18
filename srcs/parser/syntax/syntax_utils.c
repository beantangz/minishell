/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 19:24:01 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/18 13:41:12 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "syntax.h"

int skip_quoted(const char *str, int i)
{
	char quote;

	if (str[i] == '"' || str[i] == '\'')
	{
		quote = str[i];
		i++;
		while (str[i] && str[i] != quote)
			i++;
		if (str[i] == quote)
			i++; // pour sauter la fermeture
	}
	return i;
}

int	syntax_redir(char *str, char c)
{
	int	i;
	int	j;

	i = 0;
	while (str[i])
	{
		i = skip_quoted(str, i);
		if (!str[i])
			break ;
		j = 0;
		while (str[i] == c || str[i] == ' ')
		{
			if (str[i] == c)
				j++;
			i++;
		}
		if (j >= 3)
		{
			error_msg(str, i, c);
			return (1);
		}
		if (str[i])
			i++;
	}
	return (0);
}

int	syntax_redir_pos(char *str, char c, int *pos)
{
	int	i;
	int	j;

	i = 0;
	while (str[i])
	{
		i = skip_quoted(str, i);
		if (!str[i])
			break ;
		j = 0;
		while (str[i] == c || str[i] == ' ')
		{
			if (str[i] == c)
				j++;
			i++;
		}
		if (j >= 3)
		{
			*pos = i;
			return (1);
		}
		if (str[i])
			i++;
	}
	return (0);
}
