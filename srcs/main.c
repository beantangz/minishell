/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:33:26 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/19 18:07:03 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "syntax.h"
#include "signals.h"
#include "banner.h"
#include "cmd.h"
#include <readline/readline.h>
#include "builtins.h"

void minishell_loop(void)
{
    char *input;
    char **tokens;
    int count;
    t_token *token_list;
    t_command **commands;
    t_garbage *poubelle;
    int i = 0;

    setup_interactive_signals();

    while (1)
    {
       poubelle = malloc(sizeof(t_garbage));
        input = readline("Minishell > ");
        if (!input)
            break;

        handle_input_history(input);  // ajoute à l’historique

        if (check_all_syntax_errors(input))
        {
            free(input);
            continue;
        }
        tokens = split_words(input, &count);
        token_list = create_token_list(tokens, count);
        print_tokens(token_list);
        commands = token_to_command(token_list, poubelle);
        free_token_list(token_list);
        while(commands[i])
        {
            print_cmd(commands[i]);
            i++;
        }
        i = 0;
        free_tokens_array(tokens, count);
        free(input);
    }
    save_history();  // sauvegarde à la sortie
}
int	main(void)
{
    print_banner();
	minishell_loop();
	return (0);
}

