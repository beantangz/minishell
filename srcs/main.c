/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:33:26 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/15 03:45:49 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell_utils.h"

void	minishell_loop(char ***env)
{
	char		*input;
	char		**tokens;
	int			count;
	t_command	**commands;
	t_garbage	*poubelle;

	setup_interactive_signals();
	while (1)
	{
		poubelle = NULL;
		input = get_user_input(&poubelle);
		if (is_line_empty(input) || check_all_syntax_errors(input))
		{
			//cleanup(poubelle);
			free(input);
			continue ;
		}
		commands = parse_input(input, &count, &poubelle, &tokens);
		exec_pipeline(commands, env, poubelle);
		free_tokens_array(tokens, count);
		free(input);
		//cleanup(poubelle);
	}
}

int	main(int ac, char **av, char **env)
{
	(void)ac;
	(void)av;
	print_banner();
	minishell_loop(&env);
	return (0);
}
