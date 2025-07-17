/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:33:26 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/17 20:40:33 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "core/parser.h"
#include "lexer/lexer.h"
#include "syntax/syntax.h"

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
		tokens = split_words(input, &count);
		if (check_all_syntax_errors(input))
		{
			free(input);
			continue ;
		}
		token_list = create_token_list(tokens, count);
		print_tokens(token_list);
		free_token_list(token_list);
		free_tokens_array(tokens, count);
		free(input);
	}
	return (0);
}
