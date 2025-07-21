/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 19:58:16 by hsebiane          #+#    #+#             */
/*   Updated: 2025/07/21 19:08:57 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "syntax.h"

t_token_type get_token_type(const char *str)
{
	if (ft_strncmp(str, "|", 2) == 0)
		return (TK_PIPE);
	if (ft_strncmp(str, "<", 2) == 0)
		return (REDIR_IN);
	if (ft_strncmp(str, ">", 2) == 0)
		return (REDIR_OUT);
	if (ft_strncmp(str, "<<", 3) == 0)
		return (HEREDOC);
	if (ft_strncmp(str, ">>", 3) == 0)
		return (REDIR_APPEND);
	return (WORD);
}

const char	*token_type_to_str(t_token_type type)
{
	if (type == WORD)
		return ("WORD");
	else if (type == TK_PIPE)
		return ("TK_PIPE");
	else if (type == REDIR_IN)
		return ("REDIR_IN");
	else if (type == REDIR_OUT)
		return ("REDIR_OUT");
	else if (type == REDIR_APPEND)
		return ("REDIR_APPEND");
	else if (type == HEREDOC)
		return ("HEREDOC");
	else
		return ("UNKNOWN");
}

t_token *create_token_list(char **tokens, int count, t_garbage **poubelle)
{
    t_token *head = NULL;
    t_token *curr = NULL;
    t_token *new_token;
    int i = 0;

    while (i < count)
    {
        new_token = gc_malloc(sizeof(t_token), poubelle); // pas de & devant poubelle
        if (!new_token)
            return (NULL);

        new_token->value = ft_strdup(tokens[i], *poubelle); // passer *poubelle
        if (!new_token->value)
            return (NULL);

        new_token->type = get_token_type(tokens[i]);
        new_token->next = NULL;

        if (!head)
            head = new_token;
        else
            curr->next = new_token;

        curr = new_token;
        i++;
    }
    return (head);
}
