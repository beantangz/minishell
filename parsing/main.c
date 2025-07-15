/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:33:26 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/15 19:25:43 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"

int	main(void)
{
	char	*input;
	char	**tokens;
	int		count;
	t_token	*next;
	int		i;

	t_token *token_list, *tmp;
	input = NULL;
	while (1)
	{
		input = readline("Minishell > ");
		if (!input)
			return (0);
		tokens = split_words(input, &count);
		token_list = create_token_list(tokens, count);
		tmp = token_list;
		while (tmp)
		{
			printf("Token: %-10s | Type: %s\n", tmp->value,
				token_type_to_str(tmp->type));
			tmp = tmp->next;
		}
		tmp = token_list;
		while (tmp)
		{
			next = tmp->next;
			free(tmp->value);
			free(tmp);
			tmp = next;
		}
		i = 0;
		while (i < count)
		{
			free(tokens[i]);
			i++;
		}
		free(tokens);
		free(input);
	}
	return (0);
}
