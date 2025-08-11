/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_quote.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 11:58:26 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/09 11:40:08 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "syntax.h"

int	check_unclosed_quotes(const char *line)
{
	char	quote;

	while (*line)
	{
		if (*line == '\'' || *line == '"')
		{
			quote = *line++;
			while (*line && *line != quote)
				line++;
			if (!*line)
				return (1);
			line++;
		}
		else
			line++;
	}
	return (0);
}
