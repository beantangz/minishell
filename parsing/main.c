/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:33:26 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/15 12:45:13 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"

int	main(void)
{
	char			*input;
	int				count;
	char			**tokens;
	t_token_type	type;
	int				i;

	input = readline("Minishell > ");
	if (!input)
		return (1);
	printf("Commande entrée : %s\n", input);
	count = 0;
	tokens = split_words(input, &count);
	i = -1;
	while (++i < count)
	{
		type = get_token_type(tokens[i]);
		printf("Token %d: '%s' → Type: %s\n", i + 1, tokens[i],
			token_type_to_str(type));
		free(tokens[i]);
	}
	free(tokens);
	free(input);
	return (0);
}
