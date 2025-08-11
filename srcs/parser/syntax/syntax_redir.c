/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_redir.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 18:39:17 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/09 11:46:49 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "syntax.h"

int	check_redir_target(char *str, int i, int *pos)
{
	while (str[i] == ' ')
		i++;
	if (!str[i] || str[i] == '|' || str[i] == '<' || str[i] == '>')
	{
		*pos = i;
		return (1);
	}
	return (0);
}

static int	handle_redir_count(char *str, int i, char redir, int *count)
{
	*count = 0;
	while (str[i] == redir || str[i] == ' ')
	{
		if (str[i] == redir)
			(*count)++;
		i++;
	}
	return (i);
}

int	check_redirection_syntax(char *str, char redir, int *pos)
{
	int	i;
	int	count;

	i = 0;
	while (str[i])
	{
		i = skip_quoted(str, i);
		if (!str[i])
			break ;
		i = handle_redir_count(str, i, redir, &count);
		if (count >= 3)
			return (*pos = i, 1);
		if ((count == 1 || count == 2) && check_redir_target(str, i, pos))
			return (2);
		if (str[i])
			i++;
	}
	return (0);
}
