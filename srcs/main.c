/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:33:26 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/20 19:39:56 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "banner.h"
#include "builtins.h"
#include "cmd.h"
#include "lexer.h"
#include "signals.h"
#include "syntax.h"
#include <readline/readline.h>

int handle_builtin(t_command **commands)
{
    if (commands && commands[0] && commands[0]->argv && commands[0]->argv[0])
    {
        if (ft_strcmp(commands[0]->argv[0], "echo") == 0)
        {
            ft_echo(commands[0]->argv);
            return 1; // builtin exécuté
        }
        else if (ft_strcmp(commands[0]->argv[0], "pwd") == 0)
        {
            ft_pwd(commands[0]->argv);
            return 1;
        }
        else if (ft_strcmp(commands[0]->argv[0], "cd") == 0)
        {
            ft_cd(commands[0]->argv);
            return 1;
        }
    }
    return 0; // pas un builtin
}

void	minishell_loop(void)
{
	char		*input;
	char		**tokens;
	int			count;
	t_token		*token_list;
	t_command	**commands;
	t_garbage	*poubelle;
	int			i;

	i = 0;
	setup_interactive_signals();
	while (1)
	{
		poubelle = malloc(sizeof(t_garbage));
		input = readline("Minishell > ");
		if (!input)
			break ;
		handle_input_history(input); // ajoute à l’historique
		if (check_all_syntax_errors(input))
		{
			free(input);
			continue ;
		}
		tokens = split_words(input, &count);
		token_list = create_token_list(tokens, count);
		commands = token_to_command(token_list, poubelle);
		if (handle_builtin(commands))
		{
			free_tokens_array(tokens, count);
			free(input);
			continue ;
		}
		print_tokens(token_list);
		free_token_list(token_list);
		while (commands[i])
		{
			print_cmd(commands[i]);
			i++;
		}
		i = 0;
		free_tokens_array(tokens, count);
		free(input);
	}
	save_history(); // sauvegarde à la sortie
}
int	main(void)
{
	print_banner();
	minishell_loop();
	return (0);
}
