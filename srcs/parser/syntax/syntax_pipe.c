/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_pipe.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 11:56:41 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/09 11:48:25 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "syntax.h"

static int	is_invalid_pipe(int last_was_pipe, int i, int *pos)
{
	if (last_was_pipe)
	{
		if (pos)
			*pos = i;
		return (1);
	}
	return (0);
}

static int	handle_pipe_char(int *last_was_pipe, int i, int *pos)
{
	if (is_invalid_pipe(*last_was_pipe, i, pos))
		return (1);
	*last_was_pipe = 1;
	return (0);
}

static void	handle_non_pipe_char(char c, int *last_was_pipe)
{
	if (c != ' ' && c != '\t')
		*last_was_pipe = 0;
}

int	check_pipe_syntax(char *str, int *pos)
{
	int	i;
	int	last_was_pipe;
	int	tmp;

	i = 0;
	last_was_pipe = 1;
	while (str[i])
	{
		tmp = i;
		i = skip_quoted(str, i);
		if (i != tmp)
		{
			last_was_pipe = 0;
			continue ;
		}
		if (!str[i])
			break ;
		if (str[i] == '|' && handle_pipe_char(&last_was_pipe, i, pos))
			return (1);
		else if (str[i] != '|')
			handle_non_pipe_char(str[i], &last_was_pipe);
		i++;
	}
	return (is_invalid_pipe(last_was_pipe, i - 1, pos));
}
