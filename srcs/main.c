/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:33:26 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/11 12:54:27 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell_utils.h"

void	minishell_loop(char **env)
{
	char		*input;
	char		**tokens;
	int			count;
	t_command	**commands;
	t_garbage	*poubelle;

	setup_interactive_signals();
	while (1)
	{
		input = get_user_input(&poubelle);
		if (is_line_empty(input) || check_all_syntax_errors(input))
		{
			free(input);
			continue ;
		}
		commands = parse_input(input, &count, &poubelle, &tokens);
		if (!handle_builtin(commands))
			exec_pipeline(commands, env, poubelle);
		free_tokens_array(tokens, count);
		free(input);
	}
}

int	main(int ac, char **av, char **env)
{
	(void)ac;
	(void)av;
	print_banner();
	minishell_loop(env);
	return (0);
}
