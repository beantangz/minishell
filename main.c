/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:33:26 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/16 13:41:49 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer/lexer.h"
#include "parser/parser.h"

static int	check_syntax_errors(char *input)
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
static void	print_tokens(t_token *token_list)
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
static void	free_token_list(t_token *token_list)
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

static void	free_tokens_array(char **tokens, int count)
{
	for (int i = 0; i < count; i++)
		free(tokens[i]);
	free(tokens);
}
int	main(void)
{
	char	*input;
	char	**tokens;
	int		count;
	t_token	*token_list;

	while (1)
	{
		input = readline("Minishell > ");
		if (!input)
			return (0);
		if (check_syntax_errors(input))
		{
			free(input);
			continue ;
		}
		tokens = split_words(input, &count);
		if (!tokens)
		{
			free(input);
			continue;
		}
		token_list = create_token_list(tokens, count);
		print_tokens(token_list);
		free_token_list(token_list);
		free_tokens_array(tokens, count);
		free(input);
	}
	return (0);
}
