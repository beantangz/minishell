/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_quote.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 11:58:26 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/18 13:41:18 by hsebiane         ###   ########.fr       */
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
			if (!*line) // fin de ligne atteinte sans quote fermante
				return (1);
			line++; // saute la quote fermante
		}
		else
			line++;
	}
	return (0);
}
