/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hsebiane <hsebiane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 19:58:16 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/15 15:04:12 by hsebiane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
#include "libft.h"
#include "syntax.h"

t_token_type	get_token_type(const char *str)
{
	if (ft_strcmp(str, "|") == 0)
		return (TK_PIPE);
	if (ft_strcmp(str, "<") == 0)
		return (REDIR_IN);
	if (ft_strcmp(str, ">") == 0)
		return (REDIR_OUT);
	if (ft_strcmp(str, "<<") == 0)
		return (HEREDOC);
	if (ft_strcmp(str, ">>") == 0)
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

t_token	*create_token_list(char **tokens, int count)
{
	t_token	*head;
	t_token	*curr;
	t_token	*new_token;
	int		i;

	head = NULL;
	curr = NULL;
	i = 0;
	while (i < count)
	{
		new_token = malloc(sizeof(t_token));
		if (!new_token)
			return (NULL);
		new_token->value = strdup(tokens[i]);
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
