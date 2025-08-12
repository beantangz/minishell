/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 12:50:28 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/11 23:40:00 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell_utils.h"

int	is_line_empty(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] != ' ' && str[i] != '\t' && str[i] != '\n')
			return (0);
		i++;
	}
	return (1);
}

char	*get_user_input(t_garbage **poubelle)
{
	char	*input;

	*poubelle = malloc(sizeof(t_garbage));
	input = readline("Minishell > ");
	if (!input)
	{
		write(1, "exit\n", 5);
		save_history();
		exit(0);
	}
	handle_input_history(input);
	return (input);
}

t_command	**parse_input(char *input, int *count, t_garbage **poubelle,
		char ***tokens)
{
	t_token *token_list;
	t_command **commands;

	*tokens = split_words(input, count);
	token_list = create_token_list(*tokens, *count);
	merge_echo_args(token_list);
	commands = token_to_command(token_list, *poubelle);
	expand_all_variables(commands, poubelle);
	free_token_list(token_list);
	return (commands);
}