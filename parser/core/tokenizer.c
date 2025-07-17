/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 19:06:27 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/17 11:53:17 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../lexer/lexer.h"
#include "../syntax/syntax.h"
#include "parser.h"

int	check_syntax_errors(char *input)
{
	int	pos;

	if (syntax_redir_pos(input, '>', &pos))
	{
		error_msg(input, pos - 1, '>');
		return (1);
	}
	if (syntax_redir_pos(input, '<', &pos))
	{
		error_msg(input, pos - 1, '<');
		return (1);
	}
	return (0);
}

void	print_tokens(t_token *token_list)
{
	t_token	*tmp;

	tmp = token_list;
	while (tmp)
	{
		printf("Token: %-10s | Type: %s\n", tmp->value,
			token_type_to_str(tmp->type));
		tmp = tmp->next;
	}
}

void	free_token_list(t_token *token_list)
{
	t_token	*tmp;

	while (token_list)
	{
		tmp = token_list->next;
		free(token_list->value);
		free(token_list);
		token_list = tmp;
	}
}

void	free_tokens_array(char **tokens, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		free(tokens[i]);
		i++;
	}
	free(tokens);
}
