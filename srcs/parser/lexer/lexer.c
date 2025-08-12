/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mleineku <mleineku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 19:58:16 by hsebiane          #+#    #+#             */
/*   Updated: 2025/08/11 23:34:43 by mleineku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"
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

void merge_echo_args(t_token *t)
{
	t_token *a, *s, *tmp;
	char *j;
	size_t len;

	while (t)
	{
		if (t->type == WORD && !ft_strcmp(t->value, "echo"))
		{
			a = t->next;
			if (a && a->type == WORD && !ft_strcmp(a->value, "-n"))
				a = a->next;
			len = 0;
			for (s = a; s && s->type == WORD; s = s->next)
				len += ft_strlen(s->value) + 1;
			if (!a || !len) { t = t->next; continue; }
			j = malloc(len); if (!j) return;
			j[0] = '\0';
			for (s = a; s && s->type == WORD; s = s->next)
			{
				ft_strlcat(j, s->value, len);
				if (s->next && s->next->type == WORD)
					ft_strlcat(j, " ", len);
			}
			tmp = a->next;
			while (tmp != s) { t_token *f = tmp; tmp = tmp->next; free(f->value); free(f); }
			free(a->value); a->value = j; a->next = s;
		}
		t = t->next;
	}
}
