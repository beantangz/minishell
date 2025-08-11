/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_error.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 11:57:50 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/09 11:39:20 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "syntax.h"

void	error_msg(char *str, int pos, char c)
{
	(void)str;
	printf("Erreur de syntaxe du token '%c' a la position %d\n", c, pos);
}

int	check_all_syntax_errors(char *input)
{
	int	code;
	int	pos;

	if (check_unclosed_quotes(input))
	{
		fprintf(stderr, "Erreur de syntaxe : quote non fermée\n");
		return (1);
	}
	code = check_redirection_syntax(input, '>', &pos);
	if (code)
		return (error_msg(input, pos, '>'), 1);
	code = check_redirection_syntax(input, '<', &pos);
	if (code)
		return (error_msg(input, pos, '<'), 1);
	code = check_pipe_syntax(input, &pos);
	if (code)
		return (error_msg(input, pos, '|'), 1);
	return (0);
}
