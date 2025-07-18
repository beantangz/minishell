/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:33:26 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/18 14:15:32 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "syntax.h"
#include <readline/readline.h>
#include <history.h>

void minishell_loop(void)
{
    char *input;
    char **tokens;
    int count;
    t_token *token_list;

    while (1)
    {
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
        free_token_list(token_list);
        free_tokens_array(tokens, count);
        free(input);
    }
    save_history();  // sauvegarde à la sortie
}
int	main(void)
{
	minishell_loop();
	return (0);
}

