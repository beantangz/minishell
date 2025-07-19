/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_pipe.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 11:56:41 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/19 15:53:16 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "syntax.h"

int	check_pipe_syntax(char *str, int *pos)
{
	int	i;
	int	last_was_pipe;

	i = 0;
	last_was_pipe = 1;
	while (str[i])
	{
		int tmp = i;           
		i = skip_quoted(str, i);

		if (i != tmp) {
			last_was_pipe = 0;
			continue;
		}

		if (!str[i])
			break;

		if (str[i] == '|')
		{
			if (last_was_pipe)
			{
				if (pos)
					*pos = i;
				return (1);
			}
			last_was_pipe = 1;
		}
		else if (str[i] != ' ' && str[i] != '\t')
			last_was_pipe = 0;

		i++;
	}
	if (last_was_pipe)
	{
		if (pos)
			*pos = i - 1;
		return (1); // Pipe en fin de ligne
	}
	return (0);
}

